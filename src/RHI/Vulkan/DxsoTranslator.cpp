// D3D9 shader bytecode (DXSO) -> GLSL 4.50. See DxsoTranslator.h and VkShaderInterface.h.
//
// The instruction semantics (operand decoding, modifiers, ps_1_x texture ops, the D3D9 float edge cases) follow
// DXVK's dxso compiler:
//   Copyright (c) 2017 Philip Rebohle
//   Copyright (c) 2019 Joshua Ashton
//   zlib/libpng licence: This software is provided 'as-is', without any express or implied warranty. In no event
//   will the authors be held liable for any damages arising from the use of this software. Permission is granted to
//   anyone to use this software for any purpose, including commercial applications, and to alter it and
//   redistribute it freely, subject to the following restrictions: 1. The origin of this software must not be
//   misrepresented; you must not claim that you wrote the original software. If you use this software in a
//   product, an acknowledgment in the product documentation would be appreciated but is not required.
//   2. Altered source versions must be plainly marked as such, and must not be misrepresented as being the
//   original software. 3. This notice may not be removed or altered from any source distribution.
// This file is an independent GLSL-emitting reimplementation, not DXVK code.
#include "DxsoTranslator.h"

#include "VkShaderInterface.h"

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include <algorithm>
#include <map>
#include <stdexcept>

namespace rhi
{
namespace vk
{
namespace
{

// Token format

enum Opcode : uint32_t
{
    OpNop = 0, OpMov, OpAdd, OpSub, OpMad, OpMul, OpRcp, OpRsq, OpDp3, OpDp4, OpMin, OpMax, OpSlt, OpSge, OpExp,
    OpLog, OpLit, OpDst, OpLrp, OpFrc, OpM4x4, OpM4x3, OpM3x4, OpM3x3, OpM3x2, OpCall, OpCallNz, OpLoop, OpRet,
    OpEndLoop, OpLabel, OpDcl, OpPow, OpCrs, OpSgn, OpAbs, OpNrm, OpSinCos, OpRep, OpEndRep, OpIf, OpIfc, OpElse,
    OpEndIf, OpBreak, OpBreakC, OpMova, OpDefB, OpDefI,
    OpTexCoord = 64, OpTexKill, OpTex, OpTexBem, OpTexBemL, OpTexReg2Ar, OpTexReg2Gb, OpTexM3x2Pad, OpTexM3x2Tex,
    OpTexM3x3Pad, OpTexM3x3Tex, OpReserved0, OpTexM3x3Spec, OpTexM3x3VSpec, OpExpP, OpLogP, OpCnd, OpDef,
    OpTexReg2Rgb, OpTexDp3Tex, OpTexM3x2Depth, OpTexDp3, OpTexM3x3, OpTexDepth, OpCmp, OpBem, OpDp2Add, OpDsX, OpDsY,
    OpTexLdd, OpSetP, OpTexLdl, OpBreakP,
    OpPhase = 0xfffd, OpComment = 0xfffe, OpEnd = 0xffff,
};

const uint32_t kNumOpcodes = OpBreakP + 1;

const char* const kOpNames[kNumOpcodes] = {
    "nop", "mov", "add", "sub", "mad", "mul", "rcp", "rsq", "dp3", "dp4", "min", "max", "slt", "sge", "exp", "log",
    "lit", "dst", "lrp", "frc", "m4x4", "m4x3", "m3x4", "m3x3", "m3x2", "call", "callnz", "loop", "ret", "endloop",
    "label", "dcl", "pow", "crs", "sgn", "abs", "nrm", "sincos", "rep", "endrep", "if", "ifc", "else", "endif",
    "break", "breakc", "mova", "defb", "defi",
    nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
    nullptr, nullptr, nullptr,
    "texcoord", "texkill", "tex", "texbem", "texbeml", "texreg2ar", "texreg2gb", "texm3x2pad", "texm3x2tex",
    "texm3x3pad", "texm3x3tex", "reserved0", "texm3x3spec", "texm3x3vspec", "expp", "logp", "cnd", "def",
    "texreg2rgb", "texdp3tex", "texm3x2depth", "texdp3", "texm3x3", "texdepth", "cmp", "bem", "dp2add", "dsx", "dsy",
    "texldd", "setp", "texldl", "breakp",
};

// Instruction lengths for shader model 1 (SM2+ encodes the length in the opcode token); -1 = invalid.
const int8_t kSm1Length[kNumOpcodes] = {
    0, 2, 3, 3, 4, 3, 2, 2, 3, 3, 3, 3, 3, 3, 2, 2, 2, 3, 4, 2, 3, 3, 3, 3, 3, 1, 2, 2, 0, 0, 1, 2, 3, 3, 4, 2, 2, 4,
    1, 0, 1, 2, 0, 0, 0, 2, 2, 2, 5,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, -1, 3, 2, 2, 2, 4, 5, 2, 2, 2, 2, 2, 1, 4, 3, 4, 2, 2, 5, 3, 3, 2,
};

enum RegType : uint32_t
{
    RegTemp = 0, RegInput = 1, RegConst = 2, RegAddr = 3, RegTexture = 3, RegRastOut = 4, RegAttrOut = 5,
    RegTexcrdOut = 6, RegOutput = 6, RegConstInt = 7, RegColorOut = 8, RegDepthOut = 9, RegSampler = 10,
    RegConst2 = 11, RegConst3 = 12, RegConst4 = 13, RegConstBool = 14, RegLoop = 15, RegTempFloat16 = 16,
    RegMisc = 17, RegLabel = 18, RegPredicate = 19,
};

enum SrcMod : uint32_t
{
    ModNone = 0, ModNeg, ModBias, ModBiasNeg, ModSign, ModSignNeg, ModComp, ModX2, ModX2Neg, ModDz, ModDw, ModAbs,
    ModAbsNeg, ModNot,
};

enum Usage : uint32_t
{
    UsagePosition = 0, UsageBlendWeight, UsageBlendIndices, UsageNormal, UsagePSize, UsageTexcoord, UsageTangent,
    UsageBinormal, UsageTessFactor, UsagePositionT, UsageColor, UsageFog, UsageDepth, UsageSample,
};

const char* const kUsageNames[16] = {"position", "blendweight", "blendindices", "normal", "psize", "texcoord",
                                     "tangent", "binormal", "tessfactor", "positiont", "color", "fog", "depth",
                                     "sample", "usage14", "usage15"};

struct Operand
{
    uint32_t type = RegTemp, num = 0;
    uint32_t swizzle = 0xE4, mask = 0xF, mod = ModNone;
    bool sat = false, pp = false, centroid = false;
    int shift = 0;
    bool rel = false;
    uint32_t relType = RegAddr, relNum = 0, relComp = 0;
};

struct Instr
{
    uint32_t op = OpNop, control = 0;
    bool predicated = false, coissue = false, hasDst = false;
    Operand dst, pred, src[6];
    uint32_t numSrc = 0;
    uint32_t dclUsage = 0, dclIndex = 0, dclTexType = 0;
    uint32_t def[4] = {};
    size_t offset = 0;
};

struct Program
{
    bool pixel = false;
    uint32_t major = 0, minor = 0;
    size_t lengthDwords = 0;
    std::vector<Instr> instrs;
};

[[noreturn]] void Fail(const char* fmt, ...)
{
    char buf[512];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    throw std::runtime_error(buf);
}

uint32_t PopCount(uint32_t m)
{
    uint32_t n = 0;
    for (; m; m &= m - 1)
        n++;
    return n;
}

class Decoder
{
public:
    Decoder(const uint32_t* code, size_t maxDwords) : m_code(code), m_max(maxDwords) {}

    void Decode(Program& prog)
    {
        if (!m_code || m_max < 2)
            Fail("shader too short");
        const uint32_t ver = m_code[0];
        if ((ver >> 16) != 0xFFFF && (ver >> 16) != 0xFFFE)
            Fail("bad version token 0x%08x", ver);
        prog.pixel = (ver >> 16) == 0xFFFF;
        prog.major = (ver >> 8) & 0xFF;
        prog.minor = ver & 0xFF;
        if (prog.major < 1 || prog.major > 3)
            Fail("unsupported shader version %u.%u", prog.major, prog.minor);
        m_prog = &prog;

        size_t pos = 1;
        for (;;)
        {
            if (pos >= m_max)
                Fail("no end token");
            const size_t start = pos;
            const uint32_t tok = m_code[pos++];
            const uint32_t op = tok & 0xFFFF;
            if (op == OpEnd)
                break;
            if (op == OpComment)
            {
                pos += (tok >> 16) & 0x7FFF;
                continue;
            }
            uint32_t len;
            if (op == OpPhase)
                len = 0;
            else if (op >= kNumOpcodes || !kOpNames[op])
                Fail("unknown opcode 0x%x at dword %u", op, unsigned(start));
            else if (prog.major >= 2)
                len = (tok >> 24) & 0xF;
            else
            {
                if (kSm1Length[op] < 0)
                    Fail("invalid opcode %s for shader model 1", kOpNames[op]);
                len = uint32_t(kSm1Length[op]);
                if (prog.major == 1 && prog.minor == 4 && (op == OpTex || op == OpTexCoord))
                    len++;
            }
            if (pos + len > m_max)
                Fail("instruction runs past the end of the shader");
            Instr in;
            in.op = op;
            in.control = (tok >> 16) & 0xFF;
            in.predicated = (tok & (1u << 28)) != 0;
            in.coissue = (tok & 0x40000000u) != 0;
            in.offset = start;
            m_cur = pos;
            m_end = pos + len;
            DecodeOperands(in);
            pos = m_end;
            if (op != OpPhase && op != OpNop)
                prog.instrs.push_back(in);
        }
        prog.lengthDwords = pos;
    }

private:
    uint32_t Read()
    {
        if (m_cur >= m_end)
            Fail("truncated instruction");
        return m_code[m_cur++];
    }

    static void DecodeBase(Operand& r, uint32_t tok)
    {
        r.type = ((tok & 0x00001800) >> 8) | ((tok & 0x70000000) >> 28);
        r.num = tok & 0x7FF;
        r.rel = (tok & (1u << 13)) != 0;
    }

    void DecodeRelative(Operand& r, bool tokenPresent)
    {
        if (!r.rel)
            return;
        if (tokenPresent)
        {
            const uint32_t t = Read();
            r.relType = ((t & 0x00001800) >> 8) | ((t & 0x70000000) >> 28);
            r.relNum = t & 0x7FF;
            r.relComp = (t >> 16) & 3;
        }
        else
        {
            r.relType = RegAddr;  // SM1: always a0.x
            r.relNum = 0;
            r.relComp = 0;
        }
    }

    void DecodeDst(Operand& r)
    {
        const uint32_t tok = Read();
        DecodeBase(r, tok);
        r.mask = (tok >> 16) & 0xF;
        r.sat = (tok & (1u << 20)) != 0;
        r.pp = (tok & (2u << 20)) != 0;
        r.centroid = (tok & (4u << 20)) != 0;
        const uint32_t s = (tok >> 24) & 0xF;
        r.shift = int(s & 7) - int(s & 8);
        DecodeRelative(r, m_prog->major >= 3);
    }

    void DecodeSrc(Operand& r)
    {
        const uint32_t tok = Read();
        DecodeBase(r, tok);
        r.swizzle = (tok >> 16) & 0xFF;
        r.mod = (tok >> 24) & 0xF;
        DecodeRelative(r, m_prog->major >= 2);
    }

    void AddSrc(Instr& in)
    {
        if (in.numSrc >= 6)
            Fail("too many source operands");
        DecodeSrc(in.src[in.numSrc++]);
    }

    void DecodeOperands(Instr& in)
    {
        switch (in.op)
        {
            case OpIf: case OpIfc: case OpRep: case OpLoop: case OpBreakC: case OpBreakP:
                while (m_cur < m_end)
                    AddSrc(in);
                return;
            case OpDcl:
            {
                const uint32_t d = Read();
                in.dclUsage = d & 0xF;
                in.dclIndex = (d >> 16) & 0xF;
                in.dclTexType = (d >> 27) & 0xF;
                in.hasDst = true;
                DecodeDst(in.dst);
                return;
            }
            case OpDef: case OpDefI: case OpDefB:
                in.hasDst = true;
                DecodeDst(in.dst);
                for (uint32_t i = 0; i < 4 && m_cur < m_end; i++)
                    in.def[i] = Read();
                return;
            default:
                if (m_cur < m_end)
                {
                    in.hasDst = true;
                    DecodeDst(in.dst);
                }
                if (in.predicated && m_cur < m_end)
                {
                    const uint32_t tok = Read();
                    DecodeBase(in.pred, tok);
                    in.pred.swizzle = (tok >> 16) & 0xFF;
                    in.pred.mod = (tok >> 24) & 0xF;
                }
                while (m_cur < m_end)
                    AddSrc(in);
                return;
        }
    }

    const uint32_t* m_code;
    size_t m_max;
    size_t m_cur = 0, m_end = 0;
    Program* m_prog = nullptr;
};

// Text helpers

std::string Str(uint32_t v) { return std::to_string(v); }

std::string FloatLit(float f)
{
    uint32_t bits;
    memcpy(&bits, &f, 4);
    if (!isfinite(f))
    {
        char buf[48];
        snprintf(buf, sizeof(buf), "uintBitsToFloat(0x%08xu)", bits);
        return buf;
    }
    char buf[48];
    snprintf(buf, sizeof(buf), "%.9g", f);
    std::string s = buf;
    if (s.find_first_of(".eE") == std::string::npos)
        s += ".0";
    return s;
}

std::string FloatLitBits(uint32_t bits)
{
    float f;
    memcpy(&f, &bits, 4);
    return FloatLit(f);
}

const char* VecType(uint32_t n)
{
    static const char* const t[5] = {"?", "float", "vec2", "vec3", "vec4"};
    return t[n];
}

const char* IVecType(uint32_t n)
{
    static const char* const t[5] = {"?", "int", "ivec2", "ivec3", "ivec4"};
    return t[n];
}

const char* BVecType(uint32_t n)
{
    static const char* const t[5] = {"?", "bool", "bvec2", "bvec3", "bvec4"};
    return t[n];
}

std::string MaskStr(uint32_t mask)
{
    std::string s;
    for (uint32_t i = 0; i < 4; i++)
        if (mask & (1u << i))
            s += "xyzw"[i];
    return s;
}

// Selects the components of a swizzle that land in the destination write mask.
std::string SwizzleStr(uint32_t swizzle, uint32_t mask, bool* identity)
{
    std::string s;
    bool id = true;
    uint32_t n = 0;
    for (uint32_t i = 0; i < 4; i++)
    {
        if (!(mask & (1u << i)))
            continue;
        const uint32_t c = (swizzle >> (2 * i)) & 3;
        s += "xyzw"[c];
        if (c != n)
            id = false;
        n++;
    }
    if (identity)
        *identity = id && n == 4;
    return s;
}

// Removes one pair of parentheses enclosing the whole expression.
std::string StripParens(const std::string& e)
{
    if (e.size() < 2 || e.front() != '(' || e.back() != ')')
        return e;
    int depth = 0;
    for (size_t i = 0; i < e.size(); i++)
    {
        if (e[i] == '(')
            depth++;
        else if (e[i] == ')' && --depth == 0 && i != e.size() - 1)
            return e;
    }
    return e.substr(1, e.size() - 2);
}

const char* CmpOp(uint32_t c)
{
    static const char* const ops[8] = {"false", ">", "==", ">=", "<", "!=", "<=", "true"};
    return ops[c & 7];
}

const char* CmpFunc(uint32_t c)
{
    static const char* const f[8] = {"", "greaterThan", "equal", "greaterThanEqual", "lessThan", "notEqual",
                                     "lessThanEqual", ""};
    return f[c & 7];
}

const char* CmpSuffix(uint32_t c)
{
    static const char* const s[8] = {"_never", "_gt", "_eq", "_ge", "_lt", "_ne", "_le", "_always"};
    return s[c & 7];
}

// Disassembler (used for the per-instruction comments and DxsoDisassemble)

std::string RegName(const Program& p, uint32_t type, uint32_t num)
{
    switch (type)
    {
        case RegTemp: return "r" + Str(num);
        case RegInput: return "v" + Str(num);
        case RegConst: return "c" + Str(num);
        case RegConst2: return "c" + Str(num + 2048);
        case RegConst3: return "c" + Str(num + 4096);
        case RegConst4: return "c" + Str(num + 6144);
        case RegAddr: return (p.pixel ? "t" : "a") + Str(num);
        case RegRastOut: return num == 0 ? "oPos" : num == 1 ? "oFog" : "oPts";
        case RegAttrOut: return "oD" + Str(num);
        case RegTexcrdOut: return (!p.pixel && p.major >= 3 ? "o" : "oT") + Str(num);
        case RegConstInt: return "i" + Str(num);
        case RegColorOut: return "oC" + Str(num);
        case RegDepthOut: return "oDepth";
        case RegSampler: return "s" + Str(num);
        case RegConstBool: return "b" + Str(num);
        case RegLoop: return "aL";
        case RegTempFloat16: return "h" + Str(num);
        case RegMisc: return num == 0 ? "vPos" : "vFace";
        case RegLabel: return "l" + Str(num);
        case RegPredicate: return "p" + Str(num);
        default: return "?" + Str(type) + "_" + Str(num);
    }
}

std::string RelText(const Program& p, const Operand& r)
{
    if (!r.rel)
        return "";
    std::string s = "[" + RegName(p, r.relType, r.relNum);
    if (r.relType != RegLoop)
        s += std::string(".") + "xyzw"[r.relComp];
    return s + "]";
}

std::string SrcText(const Program& p, const Operand& r)
{
    std::string name = RegName(p, r.type, r.num) + RelText(p, r);
    std::string sw;
    if (r.swizzle != 0xE4)
    {
        char c[4];
        for (int i = 0; i < 4; i++)
            c[i] = "xyzw"[(r.swizzle >> (2 * i)) & 3];
        int n = 4;
        while (n > 1 && c[n - 1] == c[n - 2])
            n--;
        sw = "." + std::string(c, n);
    }
    switch (r.mod)
    {
        case ModNeg: return "-" + name + sw;
        case ModBias: return name + "_bias" + sw;
        case ModBiasNeg: return "-" + name + "_bias" + sw;
        case ModSign: return name + "_bx2" + sw;
        case ModSignNeg: return "-" + name + "_bx2" + sw;
        case ModComp: return "1-" + name + sw;
        case ModX2: return name + "_x2" + sw;
        case ModX2Neg: return "-" + name + "_x2" + sw;
        case ModDz: return name + "_dz" + sw;
        case ModDw: return name + "_dw" + sw;
        case ModAbs: return name + "_abs" + sw;
        case ModAbsNeg: return "-" + name + "_abs" + sw;
        case ModNot: return "!" + name + sw;
        default: return name + sw;
    }
}

std::string DstText(const Program& p, const Operand& r)
{
    std::string s = RegName(p, r.type, r.num) + RelText(p, r);
    if (r.mask != 0xF)
        s += "." + MaskStr(r.mask);
    return s;
}

std::string DisasmInstr(const Program& p, const Instr& in)
{
    std::string m = in.op < kNumOpcodes && kOpNames[in.op] ? kOpNames[in.op] : "?";
    if (in.op == OpTex && p.major >= 2)
        m = in.control == 1 ? "texldp" : in.control == 2 ? "texldb" : "texld";
    else if (in.op == OpTex && p.major == 1 && p.minor == 4)
        m = "texld";
    else if (in.op == OpTexCoord && p.major == 1 && p.minor == 4)
        m = "texcrd";
    else if (in.op == OpIfc || in.op == OpBreakC || in.op == OpSetP)
        m += CmpSuffix(in.control);

    if (in.op == OpDcl)
    {
        if (in.dst.type == RegSampler)
        {
            static const char* const tt[5] = {"_unknown", "_1d", "_2d", "_cube", "_volume"};
            m += in.dclTexType < 5 ? tt[in.dclTexType] : "_?";
        }
        else if (in.dst.type == RegInput || in.dst.type == RegOutput)
        {
            if (!(p.pixel && p.major < 3))
                m += std::string("_") + kUsageNames[in.dclUsage] + (in.dclIndex ? Str(in.dclIndex) : "");
        }
        if (in.dst.centroid)
            m += "_centroid";
        return m + " " + DstText(p, in.dst);
    }
    if (in.op == OpDef)
        return m + " " + RegName(p, in.dst.type, in.dst.num) + ", " + FloatLitBits(in.def[0]) + ", " +
               FloatLitBits(in.def[1]) + ", " + FloatLitBits(in.def[2]) + ", " + FloatLitBits(in.def[3]);
    if (in.op == OpDefI)
        return m + " " + RegName(p, in.dst.type, in.dst.num) + ", " + std::to_string(int32_t(in.def[0])) + ", " +
               std::to_string(int32_t(in.def[1])) + ", " + std::to_string(int32_t(in.def[2])) + ", " +
               std::to_string(int32_t(in.def[3]));
    if (in.op == OpDefB)
        return m + " " + RegName(p, in.dst.type, in.dst.num) + (in.def[0] ? ", true" : ", false");

    if (in.hasDst)
    {
        if (in.dst.sat)
            m += "_sat";
        if (in.dst.pp)
            m += "_pp";
        if (in.dst.centroid)
            m += "_centroid";
        static const char* const shifts[16] = {"", "_x2", "_x4", "_x8", "", "", "", "", "", "", "", "", "",
                                               "_d8", "_d4", "_d2"};
        m += shifts[in.dst.shift & 15];
    }
    std::string s;
    if (in.coissue)
        s += "+";
    if (in.predicated)
        s += "(" + SrcText(p, in.pred) + ") ";
    s += m;
    bool first = true;
    auto add = [&](const std::string& t) {
        s += first ? " " : ", ";
        s += t;
        first = false;
    };
    const bool labelDst = in.op == OpCall || in.op == OpCallNz || in.op == OpLabel;
    if (in.hasDst)
        add(labelDst ? RegName(p, in.dst.type, in.dst.num) : DstText(p, in.dst));
    for (uint32_t i = 0; i < in.numSrc; i++)
        add(SrcText(p, in.src[i]));
    return s;
}

std::string VersionText(const Program& p)
{
    std::string s = p.pixel ? "ps_" : "vs_";
    s += Str(p.major) + "_";
    s += (p.major == 2 && p.minor == 1) ? std::string("x") : Str(p.minor);
    return s;
}

// Translator

struct Semantic
{
    uint32_t reg, usage, index, mask;
    bool centroid;
};

class Translator
{
public:
    Translator(const Program& prog, const DxsoOptions& opt, DxsoShaderInfo& info)
        : m_prog(prog), m_opt(opt), m_info(info), m_ps(prog.pixel), m_major(prog.major), m_minor(prog.minor)
    {
    }

    std::string Translate()
    {
        m_info.isPixel = m_ps;
        m_info.major = m_major;
        m_info.minor = m_minor;
        m_cb = m_ps ? "psc" : "vsc";
        m_maxConst = !m_ps ? 256 : m_major >= 3 ? 224 : m_major == 2 ? 32 : 8;
        Scan();
        EmitBody();
        return Assemble();
    }

private:
    enum Kind { KFloat, KInt, KBool };

    struct Func
    {
        std::string name, text;
        bool closed = false;
    };

    struct Block
    {
        enum Type { If, Rep, Loop } type;
        uint32_t id;
    };

    // --- usage tracking -------------------------------------------------------------------------------------
    const Program& m_prog;
    const DxsoOptions& m_opt;
    DxsoShaderInfo& m_info;
    const bool m_ps;
    const uint32_t m_major, m_minor;
    const char* m_cb = "vsc";
    uint32_t m_maxConst = 256;

    std::map<uint32_t, const Instr*> m_defF, m_defI, m_defB;
    std::vector<Semantic> m_inDcl, m_outDcl;  // VS inputs / vs_3_0 outputs / ps_3_0 inputs
    DxsoSamplerType m_samplerDcl[16] = {};
    uint32_t m_psInCentroid = 0;  // SM2 pixel: bit n = t<n>, bit 8+n = v<n>

    uint64_t m_tempUsed = 0;
    uint32_t m_tRegUsed = 0;         // ps_1_1..1_3 t# temporaries
    uint32_t m_inUsed = 0;           // VS v#, PS SM<3: bit n = t<n> input, bit 8+n = v<n>; ps_3_0 v#
    uint32_t m_vsOutWritten = 0;     // VS SM<3: bit n = oT<n>, 8+n = oD<n>, 10 = oFog
    uint32_t m_oRegWritten = 0;      // vs_3_0 o#
    uint32_t m_oCWritten = 0;
    bool m_oPos = false, m_oPts = false, m_oDepth = false, m_a0 = false, m_aL = false, m_p0 = false;
    bool m_vPos = false, m_vFace = false, m_killed = false;
    bool m_constRel = false, m_inRel = false, m_outRel = false;
    uint32_t m_constCount = 0;
    bool m_constRead = false;
    bool m_usesInt = false, m_usesBool = false;
    bool m_needMul = false, m_needDot = false, m_needPow = false, m_needFltMax = false;
    uint32_t m_samplerUsed = 0;
    DxsoSamplerType m_samplerType[16] = {};

    std::vector<Func> m_funcs;
    size_t m_curFunc = 0;
    std::vector<Block> m_blocks;
    uint32_t m_nextBlockId = 0;
    uint32_t m_instrCount = 0;

    // --- emission helpers ------------------------------------------------------------------------------------
    std::string& Out() { return m_funcs[m_curFunc].text; }

    void Line(const std::string& s)
    {
        if (m_funcs[m_curFunc].closed)
            Fail("code after ret outside of a label");
        Out().append(4 * (m_blocks.size() + 1), ' ');
        Out() += s;
        Out() += '\n';
    }

    bool Ps1Legacy() const { return m_ps && m_major == 1 && m_minor < 4; }
    bool Legacy() const { return m_opt.legacyFloatMul; }

    bool DefValue(const Operand& r, uint32_t c, float& f) const
    {
        if (r.type != RegConst || r.rel || (r.mod != ModNone && r.mod != ModNeg))
            return false;
        auto it = m_defF.find(r.num);
        if (it == m_defF.end())
            return false;
        memcpy(&f, &it->second->def[(r.swizzle >> (2 * c)) & 3], 4);
        f = r.mod == ModNeg ? -f : f;
        return true;
    }

    // cmp/cnd of def constants: 1 for 1/0, 2 for 0/1, else 0.
    int ConstSelect(const Instr& in, uint32_t mask) const
    {
        int kind = 0;
        for (uint32_t c = 0; c < 4; c++)
        {
            float a, b;
            if (!((mask >> c) & 1))
                continue;
            if (!DefValue(in.src[1], c, a) || !DefValue(in.src[2], c, b))
                return 0;
            const int k = a == 1.0f && b == 0.0f ? 1 : a == 0.0f && b == 1.0f ? 2 : 0;
            if (!k || (kind && k != kind))
                return 0;
            kind = k;
        }
        return kind;
    }

    std::string FltMax()
    {
        m_needFltMax = true;
        return "FLT_MAX";
    }

    std::string Mul(const std::string& a, const std::string& b)
    {
        if (Legacy())
        {
            m_needMul = true;
            return "d3d_mul(" + a + ", " + b + ")";
        }
        return "(" + a + " * " + b + ")";
    }

    std::string Dot(const std::string& a, const std::string& b)
    {
        if (Legacy())
        {
            m_needDot = true;
            return "d3d_dot(" + a + ", " + b + ")";
        }
        return "dot(" + a + ", " + b + ")";
    }

    // --- pass 1 ----------------------------------------------------------------------------------------------
    void Scan()
    {
        for (const Instr& in : m_prog.instrs)
        {
            switch (in.op)
            {
                case OpDef: m_defF[in.dst.num] = &in; break;
                case OpDefI: m_defI[in.dst.num] = &in; break;
                case OpDefB: m_defB[in.dst.num] = &in; break;
                case OpDcl: ScanDcl(in); break;
                default: break;
            }
            // vs_3_0 outputs live in an array when any write to them is relatively addressed.
            if (!m_ps && m_major >= 3 && in.op != OpDcl && in.hasDst && in.dst.type == RegOutput && in.dst.rel)
                m_outRel = true;
        }
    }

    void ScanDcl(const Instr& in)
    {
        const Operand& d = in.dst;
        if (d.type == RegSampler)
        {
            if (d.num >= (m_ps ? kNumPSSamplers : kNumVSSamplers))
                Fail("sampler s%u out of range", d.num);
            DxsoSamplerType t = DxsoSamplerType::Tex2D;
            if (in.dclTexType == 3)
                t = DxsoSamplerType::Cube;
            else if (in.dclTexType == 4)
                t = DxsoSamplerType::Volume;
            m_samplerDcl[d.num] = t;
            return;
        }
        if (!m_ps)
        {
            if (d.type == RegInput)
                m_inDcl.push_back({d.num, in.dclUsage, in.dclIndex, d.mask, false});
            else if (d.type == RegOutput && m_major >= 3)
                m_outDcl.push_back({d.num, in.dclUsage, in.dclIndex, d.mask, false});
            return;
        }
        if (m_major >= 3)
        {
            if (d.type == RegInput)
                m_inDcl.push_back({d.num, in.dclUsage, in.dclIndex, d.mask, d.centroid});
            return;
        }
        if (d.centroid && d.type == RegTexture)
            m_psInCentroid |= 1u << d.num;
        if (d.centroid && d.type == RegInput)
            m_psInCentroid |= 1u << (8 + d.num);
    }

    // --- operand loads ---------------------------------------------------------------------------------------
    std::string RelIndex(const Operand& r)
    {
        if (r.relType == RegLoop)
        {
            m_aL = true;
            return "aL";
        }
        if (r.relType == RegAddr && !m_ps)
        {
            m_a0 = true;
            return std::string("a0.") + "xyzw"[r.relComp];
        }
        Fail("unsupported relative addressing register type %u", r.relType);
    }

    std::string IndexExpr(const Operand& r, uint32_t base)
    {
        std::string i = RelIndex(r);
        return base ? i + " + " + Str(base) : i;
    }

    std::string ConstRead(const Operand& r)
    {
        uint32_t idx = r.num;
        if (r.type >= RegConst2 && r.type <= RegConst4)
            idx += 2048 * (r.type - RegConst2 + 1);
        if (r.rel)
        {
            m_constRel = true;
            return "c_rel(" + IndexExpr(r, idx) + ")";
        }
        if (m_defF.count(idx))
            return "c" + Str(idx) + "_def";
        if (idx >= m_maxConst)
            Fail("constant c%u out of range", idx);
        m_constCount = std::max(m_constCount, idx + 1);
        m_constRead = true;
        return std::string(m_cb) + ".c[" + Str(idx) + "]";
    }

    std::string InputName(uint32_t type, uint32_t num)
    {
        if (!m_ps)
        {
            bool declared = false;
            for (const Semantic& s : m_inDcl)
                declared |= s.reg == num;
            if (!declared)
                Fail("input v%u read without dcl", num);
            m_inUsed |= 1u << num;
            return "v" + Str(num);
        }
        if (m_major >= 3)
        {
            m_inUsed |= 1u << num;
            return "v" + Str(num);
        }
        if (type == RegInput)
        {
            if (num >= 2)
                Fail("colour input v%u out of range", num);
            m_inUsed |= 1u << (8 + num);
            return "v" + Str(num);
        }
        if (num >= 8)
            Fail("texture coordinate t%u out of range", num);
        m_inUsed |= 1u << num;
        return (Ps1Legacy() ? "in_T" : "t") + Str(num);
    }

    // Base register value (vec4 unless noted) for a source operand.
    std::string SrcBase(const Operand& r, Kind* kind)
    {
        *kind = KFloat;
        switch (r.type)
        {
            case RegTemp:
                if (r.num >= 64)
                    Fail("temp r%u out of range", r.num);
                m_tempUsed |= uint64_t(1) << r.num;
                return "r" + Str(r.num);
            case RegInput:
                if (r.rel)
                {
                    if (!(m_major >= 3))
                        Fail("relative input addressing below SM3");
                    m_inRel = true;
                    return "v_rel(" + IndexExpr(r, r.num) + ")";
                }
                return InputName(RegInput, r.num);
            case RegConst: case RegConst2: case RegConst3: case RegConst4:
                return ConstRead(r);
            case RegAddr:  // == RegTexture
                if (!m_ps)
                {
                    m_a0 = true;
                    return "vec4(a0)";
                }
                if (Ps1Legacy())
                {
                    if (r.num >= 8)
                        Fail("t%u out of range", r.num);
                    m_tRegUsed |= 1u << r.num;
                    return "t" + Str(r.num);
                }
                return InputName(RegTexture, r.num);
            case RegConstInt:
                *kind = KInt;
                return IntConst(r.num);
            case RegConstBool:
                *kind = KBool;
                return BoolConst(r.num);
            case RegLoop:
                *kind = KInt;
                m_aL = true;
                return "aL";
            case RegMisc:
                if (r.num == 0)
                {
                    m_vPos = true;
                    return "vPos";
                }
                m_vFace = true;
                return "vFace";
            case RegPredicate:
                *kind = KBool;
                m_p0 = true;
                return "p0";
            default:
                Fail("unsupported source register %s", RegName(m_prog, r.type, r.num).c_str());
        }
    }

    std::string IntConst(uint32_t n)
    {
        if (n >= 16)
            Fail("i%u out of range", n);
        if (m_defI.count(n))
            return "i" + Str(n) + "_def";
        m_usesInt = true;
        return std::string(m_cb) + ".i[" + Str(n) + "]";
    }

    std::string BoolConst(uint32_t n)
    {
        if (n >= 16)
            Fail("b%u out of range", n);
        if (m_defB.count(n))
            return "b" + Str(n) + "_def";
        m_usesBool = true;
        return "((" + std::string(m_cb) + ".b.x >> " + Str(n) + "u) & 1u) != 0u";
    }

    // Loads a source operand as an expression with popcount(mask) components (DXVK's swizzle-by-write-mask rule).
    std::string Load(const Operand& r, uint32_t mask)
    {
        Kind kind;
        std::string base = SrcBase(r, &kind);
        const uint32_t n = PopCount(mask);
        if (kind == KBool && r.type == RegConstBool)
            return r.mod == ModNot ? "!(" + base + ")" : "(" + base + ")";
        if (kind == KInt && r.type == RegLoop)
            return base;
        if (m_ps && m_major == 1 && (r.type == RegConst || r.type == RegConst2))
            base = "clamp(" + base + ", -1.0, 1.0)";
        if (r.mod == ModDz || r.mod == ModDw)
            base = "(" + base + " / " + base + (r.mod == ModDz ? ".z" : ".w") + ")";
        bool identity;
        std::string sw = SwizzleStr(r.swizzle, mask, &identity);
        std::string e = identity ? base : base + "." + sw;
        switch (r.mod)
        {
            case ModNeg: return "-" + e;
            case ModBias: return "(" + e + " - 0.5)";
            case ModBiasNeg: return "-(" + e + " - 0.5)";
            case ModSign: return "(" + e + " * 2.0 - 1.0)";
            case ModSignNeg: return "-(" + e + " * 2.0 - 1.0)";
            case ModComp: return "(1.0 - " + e + ")";
            case ModX2: return "(" + e + " * 2.0)";
            case ModX2Neg: return "-(" + e + " * 2.0)";
            case ModAbs: return "abs(" + e + ")";
            case ModAbsNeg: return "-abs(" + e + ")";
            case ModNot: return n == 1 ? "!" + e : "not(" + e + ")";
            default: return e;
        }
    }

    // Boolean condition from a b# or p0 source (if, callnz, breakp).
    std::string Cond(const Operand& r) { return StripParens(Load(r, 1)); }

    // --- stores ----------------------------------------------------------------------------------------------
    struct Dst
    {
        std::string name;
        Kind kind = KFloat;
        bool scalar = false, forceSat = false;
    };

    Dst DstReg(const Operand& d)
    {
        Dst r;
        switch (d.type)
        {
            case RegTemp:
                if (d.num >= 64)
                    Fail("temp r%u out of range", d.num);
                m_tempUsed |= uint64_t(1) << d.num;
                r.name = "r" + Str(d.num);
                return r;
            case RegAddr:
                if (!m_ps)
                {
                    m_a0 = true;
                    r.name = "a0";
                    r.kind = KInt;
                    return r;
                }
                if (!Ps1Legacy())
                    Fail("write to input t%u", d.num);
                m_tRegUsed |= 1u << d.num;
                r.name = "t" + Str(d.num);
                return r;
            case RegRastOut:
                if (m_ps)
                    break;
                if (d.num == 0)
                {
                    m_oPos = true;
                    r.name = "oPos";
                }
                else if (d.num == 1)
                {
                    m_vsOutWritten |= 1u << kLocFog;
                    r.name = "oFog";
                    r.scalar = r.forceSat = true;
                }
                else
                {
                    m_oPts = true;
                    r.name = "oPts";
                    r.scalar = true;
                }
                return r;
            case RegAttrOut:
                if (m_ps || d.num >= 2)
                    break;
                m_vsOutWritten |= 1u << (kLocColor0 + d.num);
                r.name = "oD" + Str(d.num);
                return r;
            case RegTexcrdOut:
                if (m_ps)
                    break;
                if (m_major >= 3)
                {
                    if (d.num >= 12)
                        Fail("output o%u out of range", d.num);
                    if (d.rel)
                    {
                        m_oRegWritten = 0xFFF;
                        r.name = "o[clamp(" + IndexExpr(d, d.num) + ", 0, 11)]";
                        return r;
                    }
                    m_oRegWritten |= 1u << d.num;
                    r.name = (m_outRel ? "o[" + Str(d.num) + "]" : "o" + Str(d.num));
                    return r;
                }
                if (d.num >= 8)
                    Fail("oT%u out of range", d.num);
                m_vsOutWritten |= 1u << d.num;
                r.name = "oT" + Str(d.num);
                return r;
            case RegColorOut:
                if (!m_ps || d.num >= 4)
                    break;
                m_oCWritten |= 1u << d.num;
                r.name = "oC" + Str(d.num);
                return r;
            case RegDepthOut:
                if (!m_ps)
                    break;
                m_oDepth = true;
                r.name = "oDepth";
                r.scalar = true;
                return r;
            case RegPredicate:
                m_p0 = true;
                r.name = "p0";
                r.kind = KBool;
                return r;
            default:
                break;
        }
        Fail("unsupported destination register %s", RegName(m_prog, d.type, d.num).c_str());
    }

    static bool IsScalarDst(const Operand& d)
    {
        return (d.type == RegRastOut && d.num >= 1) || d.type == RegDepthOut;
    }

    uint32_t DstMask(const Operand& d) const { return IsScalarDst(d) ? 1u : d.mask; }

    // Stores value (n components, or 1 = broadcast) to the destination under the write mask, applying the
    // result shift, saturation, int conversion for a0 and predication.
    void Store(const Instr& in, const Operand& d, uint32_t mask, std::string v, uint32_t n)
    {
        Dst dst = DstReg(d);
        if (dst.scalar)
            mask = 1;
        if (!mask)
            return;
        const uint32_t cnt = PopCount(mask);
        if (n == 1 && cnt > 1)
            v = std::string(dst.kind == KBool ? BVecType(cnt) : VecType(cnt)) + "(" + StripParens(v) + ")";
        if (dst.kind == KFloat)
        {
            if (d.shift)
                v = "(" + v + " * " + FloatLit(d.shift > 0 ? float(1 << d.shift) : 1.0f / float(1 << -d.shift)) +
                    ")";
            if (d.sat || dst.forceSat)
                v = "clamp(" + StripParens(v) + ", 0.0, 1.0)";
        }
        else if (dst.kind == KInt)
        {
            // vs_1_1 mov to a0 floors, mova (vs_2_0+) rounds to nearest.
            const bool floorIt = !m_ps && m_major == 1 && in.op == OpMov;
            v = std::string(IVecType(cnt)) + (floorIt ? "(floor(" : "(round(") + StripParens(v) + "))";
        }
        std::string lhs = dst.name;
        if (!dst.scalar && mask != 0xF)
            lhs += "." + MaskStr(mask);
        if (in.predicated)
            v = "mix(" + lhs + ", " + StripParens(v) + ", " + StripParens(Load(in.pred, mask)) + ")";
        Line(lhs + " = " + StripParens(v) + ";");
    }

    void StoreF(const Instr& in, uint32_t mask, const std::string& v, uint32_t n) { Store(in, in.dst, mask, v, n); }

    // Builds a vector from per-component expressions selected by mask.
    static std::string Build(const std::string c[4], uint32_t mask)
    {
        std::string parts;
        uint32_t n = 0;
        for (uint32_t i = 0; i < 4; i++)
        {
            if (!(mask & (1u << i)))
                continue;
            parts += (n ? ", " : "") + StripParens(c[i]);
            n++;
        }
        if (n == 1)
            return "(" + parts + ")";
        return std::string(VecType(n)) + "(" + parts + ")";
    }

    // --- textures --------------------------------------------------------------------------------------------
    enum SampleMode { SampleRegular, SampleProj, SampleBias, SampleLod, SampleGrad };

    DxsoSamplerType SamplerType(uint32_t s)
    {
        const uint32_t limit = m_ps ? kNumPSSamplers : kNumVSSamplers;
        if (s >= limit)
            Fail("sampler s%u out of range", s);
        DxsoSamplerType t = m_samplerDcl[s];
        if (m_ps && m_major == 1)
            t = s < 4 ? m_opt.ps1xSamplerTypes[s] : DxsoSamplerType::Tex2D;
        if (t == DxsoSamplerType::None)
            t = DxsoSamplerType::Tex2D;
        m_samplerUsed |= 1u << s;
        m_samplerType[s] = t;
        return t;
    }

    bool IsShadow(uint32_t s, DxsoSamplerType t) const
    {
        return m_ps && t != DxsoSamplerType::Volume && ((m_opt.shadowSamplerMask >> s) & 1);
    }

    bool Ps1Projected(uint32_t stage) const { return ((m_opt.ps1xProjectedMask >> stage) & 1) != 0; }

    // Returns a vec4 sample of s<n>; coord is an atomic vec4 expression.
    std::string Sample(uint32_t s, std::string coord, SampleMode mode, const std::string& gx = "",
                       const std::string& gy = "")
    {
        const DxsoSamplerType t = SamplerType(s);
        const bool shadow = IsShadow(s, t);
        const std::string name = "s" + Str(s);
        if (mode == SampleProj && t == DxsoSamplerType::Cube)
        {
            coord = "(" + coord + " / " + coord + ".w)";
            mode = SampleRegular;
        }
        if (!m_ps && mode == SampleRegular)
            mode = SampleLod, coord = "vec4(" + coord + ".xyz, 0.0)";
        std::string c;
        if (shadow)
            c = t == DxsoSamplerType::Cube ? coord : coord + ".xyz";
        else
            c = t == DxsoSamplerType::Tex2D ? coord + ".xy" : coord + ".xyz";
        std::string e;
        switch (mode)
        {
            case SampleRegular: e = "texture(" + name + ", " + c + ")"; break;
            case SampleProj: e = "textureProj(" + name + ", " + coord + ")"; break;
            case SampleBias: e = "texture(" + name + ", " + c + ", " + coord + ".w)"; break;
            case SampleLod: e = "textureLod(" + name + ", " + c + ", " + coord + ".w)"; break;
            case SampleGrad: e = "textureGrad(" + name + ", " + c + ", " + gx + ", " + gy + ")"; break;
        }
        if (shadow)
        {
            if (t == DxsoSamplerType::Cube && mode == SampleLod)
                Fail("textureLod on a cube shadow sampler");
            e = "vec4(" + e + ")";
        }
        return e;
    }

    uint32_t SamplerDims(uint32_t s) { return SamplerType(s) == DxsoSamplerType::Tex2D ? 2 : 3; }

    // Applies the sampler swizzle (SM2+) and the write mask to a sampled vec4 and stores it.
    void StoreSample(const Instr& in, const std::string& sample, uint32_t swizzle)
    {
        const uint32_t mask = in.dst.mask;
        bool identity;
        std::string sw = SwizzleStr(swizzle, mask, &identity);
        Store(in, in.dst, mask, identity ? sample : sample + "." + sw, PopCount(mask));
    }

    std::string TexCoordIn(uint32_t stage)
    {
        if (stage >= 8)
            Fail("texture stage %u out of range", stage);
        m_inUsed |= 1u << stage;
        return (Ps1Legacy() ? "in_T" : "t") + Str(stage);
    }

    // ps_1_x: texcoord of the stage, divided by w when the stage is projected (not for cube maps).
    std::string Ps1Coord(uint32_t stage, bool* projected)
    {
        *projected = Ps1Projected(stage) && SamplerType(stage) != DxsoSamplerType::Cube;
        return TexCoordIn(stage);
    }

    void EmitTexture(const Instr& in)
    {
        const uint32_t m = in.dst.num;
        switch (in.op)
        {
            case OpTex:
            {
                if (m_major >= 2)
                {
                    const uint32_t s = in.src[1].num;
                    const SampleMode mode =
                        in.control == 1 ? SampleProj : in.control == 2 ? SampleBias : SampleRegular;
                    StoreSample(in, Sample(s, Load(in.src[0], 0xF), mode), in.src[1].swizzle);
                }
                else if (m_minor == 4)
                {
                    const bool proj = Ps1Projected(m) && SamplerType(m) != DxsoSamplerType::Cube;
                    StoreSample(in, Sample(m, Load(in.src[0], 0xF), proj ? SampleProj : SampleRegular), 0xE4);
                }
                else
                {
                    bool proj;
                    std::string c = Ps1Coord(m, &proj);
                    StoreSample(in, Sample(m, c, proj ? SampleProj : SampleRegular), 0xE4);
                }
                return;
            }
            case OpTexLdl:
                StoreSample(in, Sample(in.src[1].num, Load(in.src[0], 0xF), SampleLod), in.src[1].swizzle);
                return;
            case OpTexLdd:
            {
                const uint32_t s = in.src[1].num;
                const uint32_t gm = SamplerDims(s) == 2 ? 0x3 : 0x7;
                StoreSample(in,
                            Sample(s, Load(in.src[0], 0xF), SampleGrad, Load(in.src[2], gm), Load(in.src[3], gm)),
                            in.src[1].swizzle);
                return;
            }
            case OpTexBem:
            case OpTexBemL:
            {
                bool proj;
                std::string c = Ps1Coord(m, &proj);
                if (proj)
                    c = "(" + c + " / " + c + ".w)";
                const std::string src = Load(in.src[0], 0xF);
                const std::string bm = "rs.bumpEnvMat[" + Str(m) + "]";
                const std::string coord = "vec4(" + c + ".x + dot(" + bm + ".xz, " + src + ".xy), " + c +
                                          ".y + dot(" + bm + ".yw, " + src + ".xy), " + c + ".zw)";
                std::string smp = Sample(m, coord, SampleRegular);
                if (in.op == OpTexBemL)
                    smp = "(" + smp + " * clamp(" + src + ".z * rs.bumpEnvLum[" + Str(m) + "].x + rs.bumpEnvLum[" +
                          Str(m) + "].y, 0.0, 1.0))";
                StoreSample(in, smp, 0xE4);
                return;
            }
            case OpTexReg2Ar:
            case OpTexReg2Gb:
            case OpTexReg2Rgb:
            {
                const char* sw = in.op == OpTexReg2Ar ? ".wxxx" : in.op == OpTexReg2Gb ? ".yzzz" : ".xyzz";
                StoreSample(in, Sample(m, Load(in.src[0], 0xF) + sw, SampleRegular), 0xE4);
                return;
            }
            case OpTexM3x2Tex:
            case OpTexM3x3Tex:
            case OpTexM3x3Spec:
            case OpTexM3x3VSpec:
            case OpTexM3x3:
            case OpTexM3x2Depth:
            {
                const bool two = in.op == OpTexM3x2Tex || in.op == OpTexM3x2Depth;
                const uint32_t count = two ? 2 : 3;
                if (m + 1 < count)
                    Fail("bad texm3x* register t%u", m);
                const std::string n = Load(in.src[0], 0x7);
                std::string d[3];
                for (uint32_t i = 0; i < count; i++)
                    d[i] = "dot(" + TexCoordIn(m - (count - 1) + i) + ".xyz, " + n + ")";
                if (in.op == OpTexM3x2Depth)
                {
                    m_oDepth = true;
                    Line("oDepth = (" + d[1] + " == 0.0) ? 1.0 : " + d[0] + " / " + d[1] + ";");
                    return;
                }
                if (in.op == OpTexM3x3)
                {
                    const std::string c[4] = {d[0], d[1], d[2], "1.0"};
                    Store(in, in.dst, in.dst.mask, Build(c, in.dst.mask), PopCount(in.dst.mask));
                    return;
                }
                std::string coord;
                if (two)
                    coord = "vec4(" + d[0] + ", " + d[1] + ", 0.0, 0.0)";
                else if (in.op == OpTexM3x3Tex)
                    coord = "vec4(" + d[0] + ", " + d[1] + ", " + d[2] + ", 0.0)";
                else
                {
                    std::string eye;
                    if (in.op == OpTexM3x3Spec)
                        eye = Load(in.src[1], 0x7);
                    else
                        eye = "vec3(" + TexCoordIn(m - 2) + ".w, " + TexCoordIn(m - 1) + ".w, " + TexCoordIn(m) +
                              ".w)";
                    coord = "vec4(-reflect(normalize(" + eye + "), normalize(vec3(" + d[0] + ", " + d[1] + ", " +
                            d[2] + "))), 0.0)";
                }
                StoreSample(in, Sample(m, coord, SampleRegular), 0xE4);
                return;
            }
            case OpTexDp3Tex:
            case OpTexDp3:
            {
                const std::string dp = "dot(" + TexCoordIn(m) + ".xyz, " + Load(in.src[0], 0x7) + ")";
                if (in.op == OpTexDp3)
                    Store(in, in.dst, in.dst.mask, dp, 1);
                else
                    StoreSample(in, Sample(m, "vec4(" + dp + ", 0.0, 0.0, 0.0)", SampleRegular), 0xE4);
                return;
            }
            default:
                Fail("unhandled texture op %s", kOpNames[in.op]);
        }
    }

    // --- flow control ----------------------------------------------------------------------------------------
    void BeginFunc(const std::string& name)
    {
        Func f;
        f.name = name;
        m_funcs.push_back(f);
        m_curFunc = m_funcs.size() - 1;
    }

    void Open(Block::Type t, const std::string& header)
    {
        Line(header + " {");
        m_blocks.push_back({t, m_nextBlockId++});
    }

    Block Close(Block::Type t, const char* what)
    {
        if (m_blocks.empty() || m_blocks.back().type != t)
            Fail("unbalanced %s", what);
        Block b = m_blocks.back();
        m_blocks.pop_back();
        Line("}");
        return b;
    }

    bool InLoop() const
    {
        for (const Block& b : m_blocks)
            if (b.type != Block::If)
                return true;
        return false;
    }

    std::string Compare(uint32_t c, const std::string& a, const std::string& b)
    {
        if ((c & 7) == 0 || (c & 7) == 7)
            return CmpOp(c);
        return a + " " + CmpOp(c) + " " + b;
    }

    void EmitFlow(const Instr& in)
    {
        switch (in.op)
        {
            case OpIf: Open(Block::If, "if (" + Cond(in.src[0]) + ")"); return;
            case OpIfc:
                Open(Block::If, "if (" + Compare(in.control, Load(in.src[0], 1), Load(in.src[1], 1)) + ")");
                return;
            case OpElse:
                if (m_blocks.empty() || m_blocks.back().type != Block::If)
                    Fail("else without if");
                m_blocks.pop_back();
                Line("} else {");
                m_blocks.push_back({Block::If, m_nextBlockId++});
                return;
            case OpEndIf: Close(Block::If, "endif"); return;
            case OpRep:
            {
                const std::string n = "rep" + Str(m_nextBlockId);
                Open(Block::Rep, "for (int " + n + " = 0; " + n + " < " + IntConst(in.src[0].num) + ".x; " + n + "++)");
                return;
            }
            case OpEndRep: Close(Block::Rep, "endrep"); return;
            case OpLoop:
            {
                const uint32_t id = m_nextBlockId;
                const std::string i = IntConst(in.src[1].num), n = "loop" + Str(id);
                m_aL = true;
                if (InLoop())
                    Line("int aL_save" + Str(id) + " = aL;");
                Line("aL = " + i + ".y;");
                Open(Block::Loop, "for (int " + n + " = 0; " + n + " < " + i + ".x; " + n + "++, aL += " + i + ".z)");
                return;
            }
            case OpEndLoop:
            {
                Block b = Close(Block::Loop, "endloop");
                if (InLoop())
                    Line("aL = aL_save" + Str(b.id) + ";");
                return;
            }
            case OpBreak:
                if (!InLoop())
                    Fail("break outside a loop");
                Line("break;");
                return;
            case OpBreakC:
                if (!InLoop())
                    Fail("break outside a loop");
                Line("if (" + Compare(in.control, Load(in.src[0], 1), Load(in.src[1], 1)) + ") break;");
                return;
            case OpBreakP:
                if (!InLoop())
                    Fail("break outside a loop");
                Line("if (" + Cond(in.src[0]) + ") break;");
                return;
            case OpCall: Line("L" + Str(in.dst.num) + "();"); return;
            case OpCallNz: Line("if (" + Cond(in.src[0]) + ") L" + Str(in.dst.num) + "();"); return;
            case OpLabel:
                if (!m_blocks.empty())
                    Fail("label inside flow control");
                m_funcs[m_curFunc].closed = true;
                BeginFunc("L" + Str(in.dst.num));
                return;
            case OpRet:
                if (m_blocks.empty())
                    m_funcs[m_curFunc].closed = true;
                else
                    Line("return;");
                return;
            default:
                Fail("unhandled flow op %s", kOpNames[in.op]);
        }
    }

    // --- arithmetic ------------------------------------------------------------------------------------------
    void EmitAlu(const Instr& in)
    {
        const uint32_t m = DstMask(in.dst);
        const uint32_t n = PopCount(m);
        auto L = [&](int i) { return Load(in.src[i], m); };
        const std::string vt = VecType(n);
        std::string v;
        switch (in.op)
        {
            case OpMov: case OpMova: v = L(0); break;
            case OpAdd: v = "(" + L(0) + " + " + L(1) + ")"; break;
            case OpSub: v = "(" + L(0) + " - " + L(1) + ")"; break;
            case OpMul: v = Mul(L(0), L(1)); break;
            case OpMad:
                v = Legacy() ? "(" + Mul(L(0), L(1)) + " + " + L(2) + ")" : "(" + L(0) + " * " + L(1) + " + " + L(2) + ")";
                break;
            case OpMin: v = "min(" + L(0) + ", " + L(1) + ")"; break;
            case OpMax: v = "max(" + L(0) + ", " + L(1) + ")"; break;
            case OpFrc: v = "fract(" + L(0) + ")"; break;
            case OpAbs: v = "abs(" + L(0) + ")"; break;
            case OpSgn: v = "sign(" + L(0) + ")"; break;
            case OpDsX: v = "dFdx(" + L(0) + ")"; break;
            case OpDsY: v = "dFdy(" + L(0) + ")"; break;
            case OpRcp:
                v = "(1.0 / " + L(0) + ")";
                if (!Legacy())
                    v = "min(" + StripParens(v) + ", " + FltMax() + ")";
                break;
            case OpRsq:
                v = "inversesqrt(abs(" + L(0) + "))";
                if (!Legacy())
                    v = "min(" + v + ", " + FltMax() + ")";
                break;
            case OpExp:
            case OpExpP:
                if (in.op == OpExpP && m_major < 2)
                {
                    const std::string s = Load(in.src[0], 1);
                    const std::string c[4] = {"exp2(floor(" + s + "))", "fract(" + s + ")", "exp2(" + s + ")", "1.0"};
                    v = Build(c, m);
                    break;
                }
                v = "exp2(" + L(0) + ")";
                if (!Legacy())
                    v = "min(" + v + ", " + FltMax() + ")";
                break;
            case OpLog:
            case OpLogP:
                v = "log2(abs(" + L(0) + "))";
                if (!Legacy())
                    v = "max(" + v + ", -" + FltMax() + ")";
                break;
            case OpPow:
                m_needPow = true;
                v = "d3d_pow(" + L(0) + ", " + L(1) + ")";
                break;
            case OpSlt:
            case OpSge:
            {
                const char* op = in.op == OpSlt ? "<" : ">=";
                if (n == 1 && m_opt.flatSelects)
                    v = "float(" + L(0) + " " + op + " " + L(1) + ")";
                else if (n == 1)
                    v = "((" + L(0) + " " + op + " " + L(1) + ") ? 1.0 : 0.0)";
                else
                    v = vt + "(" + (in.op == OpSlt ? "lessThan(" : "greaterThanEqual(") + L(0) + ", " + L(1) + "))";
                break;
            }
            case OpCmp:
            case OpCnd:
            {
                const bool cmp = in.op == OpCmp;
                const int kind = m_opt.flatSelects ? ConstSelect(in, m) : 0;
                if (kind)
                {
                    std::string c = n == 1 ? L(0) + (cmp ? " >= 0.0" : " > 0.5")
                                           : std::string(cmp ? "greaterThanEqual(" : "greaterThan(") + L(0) + ", " +
                                                 vt + (cmp ? "(0.0))" : "(0.5))");
                    if (kind == 2)
                        c = n == 1 ? "!(" + c + ")" : "not(" + c + ")";
                    v = std::string(vt) + "(" + c + ")";
                }
                else if (n == 1 && m_opt.flatSelects)
                    v = "mix(" + L(2) + ", " + L(1) + ", " + L(0) + (cmp ? " >= 0.0" : " > 0.5") + ")";
                else if (n == 1)
                    v = "((" + L(0) + (cmp ? " >= 0.0" : " > 0.5") + ") ? " + L(1) + " : " + L(2) + ")";
                else
                    v = "mix(" + L(2) + ", " + L(1) + ", " + (cmp ? "greaterThanEqual(" : "greaterThan(") + L(0) +
                        ", " + vt + (cmp ? "(0.0)))" : "(0.5)))");
                break;
            }
            case OpLrp:
                if (Legacy())
                    v = "(" + Mul(L(0), "(" + L(1) + " - " + L(2) + ")") + " + " + L(2) + ")";
                else
                    v = "mix(" + L(2) + ", " + L(1) + ", " + L(0) + ")";
                break;
            case OpDp3: StoreF(in, m, Dot(Load(in.src[0], 0x7), Load(in.src[1], 0x7)), 1); return;
            case OpDp4: StoreF(in, m, Dot(Load(in.src[0], 0xF), Load(in.src[1], 0xF)), 1); return;
            case OpDp2Add:
                StoreF(in, m, "(" + Dot(Load(in.src[0], 0x3), Load(in.src[1], 0x3)) + " + " + Load(in.src[2], 1) + ")",
                       1);
                return;
            case OpNrm:
            {
                const std::string s3 = Load(in.src[0], 0x7);
                std::string rl = "inversesqrt(" + Dot(s3, s3) + ")";
                if (!Legacy())
                    rl = "min(" + rl + ", " + FltMax() + ")";
                v = Mul(L(0), n == 1 ? rl : vt + "(" + rl + ")");
                break;
            }
            case OpCrs:
            {
                const uint32_t cm = m & 0x7;
                const std::string a = Load(in.src[0], 0x7), b = Load(in.src[1], 0x7);
                std::string cr = Legacy() ? "(" + Mul(a + ".yzx", b + ".zxy") + " - " + Mul(a + ".zxy", b + ".yzx") + ")"
                                          : "cross(" + a + ", " + b + ")";
                StoreF(in, cm, cm == 0x7 ? cr : cr + "." + MaskStr(cm), PopCount(cm));
                return;
            }
            case OpSinCos:
            {
                const uint32_t sm = m & 0x3;
                const std::string s = Load(in.src[0], 1);
                const std::string c[4] = {"cos(" + s + ")", "sin(" + s + ")", "", ""};
                StoreF(in, sm, Build(c, sm), PopCount(sm));
                return;
            }
            case OpLit:
            {
                const std::string s = Load(in.src[0], 0xF);
                const std::string c[4] = {
                    "1.0", "max(" + s + ".x, 0.0)",
                    "((" + s + ".x >= 0.0 && " + s + ".y >= 0.0) ? pow(max(" + s + ".y, 0.0), clamp(" + s +
                        ".w, -127.9961, 127.9961)) : 0.0)",
                    "1.0"};
                v = Build(c, m);
                break;
            }
            case OpDst:
            {
                const std::string a = Load(in.src[0], 0xF), b = Load(in.src[1], 0xF);
                const std::string c[4] = {"1.0", Mul(a + ".y", b + ".y"), a + ".z", b + ".w"};
                v = Build(c, m);
                break;
            }
            case OpBem:
            {
                const uint32_t bm = m & 0x3;
                const std::string a = Load(in.src[0], 0x3), b = Load(in.src[1], 0x3);
                const std::string mat = "rs.bumpEnvMat[" + Str(in.dst.num) + "]";
                const std::string c[4] = {a + ".x + dot(" + mat + ".xz, " + b + ")",
                                          a + ".y + dot(" + mat + ".yw, " + b + ")", "", ""};
                StoreF(in, bm, Build(c, bm), PopCount(bm));
                return;
            }
            case OpSetP:
            {
                std::string a = L(0), b = L(1);
                const uint32_t c = in.control & 7;
                if (c == 0 || c == 7)
                    v = n == 1 ? CmpOp(c) : std::string(BVecType(n)) + "(" + CmpOp(c) + ")";
                else if (n == 1)
                    v = "(" + a + " " + CmpOp(c) + " " + b + ")";
                else
                    v = std::string(CmpFunc(c)) + "(" + a + ", " + b + ")";
                break;
            }
            default:
                Fail("unhandled opcode %s", kOpNames[in.op]);
        }
        StoreF(in, m, v, n);
    }

    void EmitMatrix(const Instr& in)
    {
        uint32_t dots = 4, comps = 4;
        switch (in.op)
        {
            case OpM4x4: break;
            case OpM4x3: comps = 3; break;
            case OpM3x4: dots = 3; break;
            case OpM3x3: dots = 3, comps = 3; break;
            case OpM3x2: dots = 3, comps = 2; break;
            default: break;
        }
        const uint32_t sm = dots == 4 ? 0xF : 0x7;
        const uint32_t m = in.dst.mask & ((1u << comps) - 1);
        const std::string a = Load(in.src[0], sm);
        std::string c[4];
        for (uint32_t i = 0; i < comps; i++)
        {
            if (!(m & (1u << i)))
                continue;
            Operand row = in.src[1];
            row.num += i;
            c[i] = Dot(a, Load(row, sm));
        }
        StoreF(in, m, Build(c, m), PopCount(m));
    }

    void EmitKill(const Instr& in)
    {
        std::string e;
        uint32_t n = 3;
        if (Ps1Legacy())
            e = TexCoordIn(in.dst.num) + ".xyz";
        else
        {
            Operand r = in.dst;
            r.swizzle = 0xE4;
            r.mod = ModNone;
            const uint32_t mask = m_major >= 2 ? in.dst.mask : 0x7;
            n = PopCount(mask);
            e = Load(r, mask);
        }
        m_killed = true;
        if (n == 1)
            Line("if (" + e + " < 0.0) d3d_killed = true;");
        else
            Line("if (any(lessThan(" + e + ", " + VecType(n) + "(0.0)))) d3d_killed = true;");
    }

    void EmitInstr(const Instr& in)
    {
        switch (in.op)
        {
            case OpDcl: case OpDef: case OpDefI: case OpDefB: case OpNop:
            case OpTexM3x2Pad: case OpTexM3x3Pad:
                return;
            default:
                break;
        }
        m_instrCount++;
        if (in.op == OpLabel)
        {
            EmitFlow(in);
            Line("// " + DisasmInstr(m_prog, in));
            return;
        }
        const bool closer = in.op == OpElse || in.op == OpEndIf || in.op == OpEndRep || in.op == OpEndLoop;
        if (!closer && (in.op != OpRet || !m_blocks.empty()))
            Line("// " + DisasmInstr(m_prog, in));
        switch (in.op)
        {
            case OpIf: case OpIfc: case OpElse: case OpEndIf: case OpRep: case OpEndRep: case OpLoop:
            case OpEndLoop: case OpBreak: case OpBreakC: case OpBreakP: case OpCall: case OpCallNz: case OpRet:
                EmitFlow(in);
                return;
            case OpM4x4: case OpM4x3: case OpM3x4: case OpM3x3: case OpM3x2:
                EmitMatrix(in);
                return;
            case OpTex: case OpTexLdl: case OpTexLdd: case OpTexBem: case OpTexBemL: case OpTexReg2Ar:
            case OpTexReg2Gb: case OpTexReg2Rgb: case OpTexM3x2Tex: case OpTexM3x3Tex: case OpTexM3x3Spec:
            case OpTexM3x3VSpec: case OpTexM3x3: case OpTexM3x2Depth: case OpTexDp3Tex: case OpTexDp3:
                EmitTexture(in);
                return;
            case OpTexCoord:
                if (m_major == 1 && m_minor == 4)
                    Store(in, in.dst, in.dst.mask, Load(in.src[0], in.dst.mask), PopCount(in.dst.mask));
                else
                {
                    const std::string t = TexCoordIn(in.dst.num);
                    bool identity;
                    std::string sw = SwizzleStr(0xE4, in.dst.mask, &identity);
                    std::string e = "vec4(clamp(" + t + ".xyz, 0.0, 1.0), 1.0)";
                    Store(in, in.dst, in.dst.mask, identity ? e : e + "." + sw, PopCount(in.dst.mask));
                }
                return;
            case OpTexKill: EmitKill(in); return;
            case OpTexDepth:
            {
                Operand r = in.dst;
                r.mod = ModNone;
                r.swizzle = 0x00;
                const std::string x = Load(r, 1);
                r.swizzle = 0x55;
                m_oDepth = true;
                Line("oDepth = " + x + " / " + Load(r, 1) + ";");
                return;
            }
            default:
                EmitAlu(in);
                return;
        }
    }

    void EmitBody()
    {
        BeginFunc("shader_main");
        const auto& ins = m_prog.instrs;
        for (size_t i = 0; i < ins.size(); i++)
        {
            // ps_1_x: a co-issued cnd executes before its parent unless the parent is a cnd too (DXVK).
            if (i + 1 < ins.size() && ins[i + 1].coissue && ins[i + 1].op == OpCnd && ins[i].op != OpCnd)
            {
                EmitInstr(ins[i + 1]);
                EmitInstr(ins[i]);
                i++;
                continue;
            }
            EmitInstr(ins[i]);
        }
        if (!m_blocks.empty())
            Fail("unterminated flow control block");
        m_info.instructionCount = m_instrCount;
    }

    // --- final assembly --------------------------------------------------------------------------------------
    static std::string SemName(const Semantic& s)
    {
        return std::string(kUsageNames[s.usage & 15]) + Str(s.index);
    }

    std::string Assemble()
    {
        const char* sp = m_ps ? "PS" : "VS";
        std::string h = "#version 450\n";
        h += "// " + VersionText(m_prog) + ", " + Str(m_instrCount) + " instructions (translated from D3D9 bytecode)\n\n";

        // ps_1_x: r0 is the colour output.
        if (m_ps && m_major == 1)
        {
            m_tempUsed |= 1;
            m_oCWritten |= 1;
        }

        // Constants
        if (m_constRel)
            m_constCount = m_maxConst;
        if (m_constCount == 0)
            m_constCount = 1;
        m_info.floatConstCount = m_constCount;
        m_info.usesIntConsts = m_usesInt;
        m_info.usesBoolConsts = m_usesBool;
        if (m_constRead || m_constRel || m_usesInt || m_usesBool)
            h += "layout(set = 1, binding = " + Str(m_ps ? kBindingPSConsts : kBindingVSConsts) +
                 ", std140) uniform " + sp + "Consts {\n    ivec4 i[16];\n    uvec4 b;\n    vec4 c[" +
                 Str(m_constCount) + "];\n} " + m_cb + ";\n";
        h += kGlslRenderStateBlock;
        h += "\n";

        // Samplers
        for (uint32_t s = 0; s < 16; s++)
        {
            if (!(m_samplerUsed & (1u << s)))
                continue;
            const DxsoSamplerType t = m_samplerType[s];
            m_info.samplers[s] = t;
            m_info.samplerMask |= 1u << s;
            std::string type = t == DxsoSamplerType::Cube ? "samplerCube" : t == DxsoSamplerType::Volume ? "sampler3D"
                                                                                                         : "sampler2D";
            if (IsShadow(s, t))
                type += "Shadow";
            h += "layout(set = 0, binding = " + Str((m_ps ? kBindingPSSampler0 : kBindingVSSampler0) + s) +
                 ") uniform " + type + " s" + Str(s) + ";\n";
        }
        if (m_samplerUsed)
            h += "\n";

        std::string globals, mainPre, mainPost;
        if (m_ps)
            AssemblePixelIo(h, globals, mainPre, mainPost);
        else
            AssembleVertexIo(h, globals, mainPost);

        // Defined constants
        std::string defs;
        for (auto& d : m_defF)
            defs += "const vec4 c" + Str(d.first) + "_def = vec4(" + FloatLitBits(d.second->def[0]) + ", " +
                    FloatLitBits(d.second->def[1]) + ", " + FloatLitBits(d.second->def[2]) + ", " +
                    FloatLitBits(d.second->def[3]) + ");\n";
        for (auto& d : m_defI)
            defs += "const ivec4 i" + Str(d.first) + "_def = ivec4(" + std::to_string(int32_t(d.second->def[0])) +
                    ", " + std::to_string(int32_t(d.second->def[1])) + ", " +
                    std::to_string(int32_t(d.second->def[2])) + ", " + std::to_string(int32_t(d.second->def[3])) +
                    ");\n";
        for (auto& d : m_defB)
            defs += "const bool b" + Str(d.first) + "_def = " + (d.second->def[0] ? "true" : "false") + ";\n";
        if (m_needFltMax)
            defs += "const float FLT_MAX = 3.402823466e+38;\n";

        // Registers
        for (uint32_t r = 0; r < 64; r++)
            if (m_tempUsed & (uint64_t(1) << r))
                globals += "vec4 r" + Str(r) + " = vec4(0.0);\n";
        for (uint32_t t = 0; t < 8; t++)
            if (m_tRegUsed & (1u << t))
                globals += "vec4 t" + Str(t) + " = vec4(0.0);\n";
        if (m_a0)
            globals += "ivec4 a0 = ivec4(0);\n";
        if (m_aL)
            globals += "int aL = 0;\n";
        if (m_p0)
            globals += "bvec4 p0 = bvec4(false);\n";

        std::string helpers;
        if (m_ps)
            helpers += kGlslPixelHelpers;
        else
            helpers += kGlslVertexClip;
        helpers += LegacyHelpers();
        if (m_constRel)
        {
            helpers += "vec4 c_rel(int i) {\n";
            for (auto& d : m_defF)
                helpers += "    if (i == " + Str(d.first) + ") return c" + Str(d.first) + "_def;\n";
            helpers += "    return uint(i) < " + Str(m_constCount) + "u ? " + m_cb + ".c[i] : vec4(0.0);\n}\n";
        }
        if (m_inRel)
        {
            helpers += "vec4 v_rel(int i) {\n";
            for (uint32_t r = 0; r < 16; r++)
                if (m_inUsed & (1u << r))
                    helpers += "    if (i == " + Str(r) + ") return v" + Str(r) + ";\n";
            helpers += "    return vec4(0.0);\n}\n";
        }

        std::string out = h;
        if (!defs.empty())
            out += defs + "\n";
        if (!globals.empty())
            out += globals + "\n";
        out += helpers + "\n";
        for (size_t i = 1; i < m_funcs.size(); i++)
            out += "void " + m_funcs[i].name + "();\n";
        for (const Func& f : m_funcs)
            out += "void " + f.name + "() {\n" + f.text + "}\n\n";
        out += "void main() {\n" + mainPre + "    shader_main();\n" + mainPost + "}\n";
        return out;
    }

    std::string LegacyHelpers()
    {
        std::string s;
        if (m_needMul)
        {
            s += "float d3d_mul(float a, float b) { return (b == 0.0 ? 0.0 : a) * (a == 0.0 ? 0.0 : b); }\n";
            for (int n = 2; n <= 4; n++)
            {
                const std::string t = VecType(n);
                s += t + " d3d_mul(" + t + " a, " + t + " b) { return mix(a, " + t + "(0.0), equal(b, " + t +
                     "(0.0))) * mix(b, " + t + "(0.0), equal(a, " + t + "(0.0))); }\n";
            }
        }
        if (m_needDot)
        {
            for (int n = 2; n <= 4; n++)
            {
                const std::string t = VecType(n);
                s += "float d3d_dot(" + t + " a, " + t + " b) { return dot(mix(a, " + t + "(0.0), equal(b, " + t +
                     "(0.0))), mix(b, " + t + "(0.0), equal(a, " + t + "(0.0)))); }\n";
            }
        }
        if (m_needPow)
        {
            // pow(abs(a), b), with pow(x, 0) = 1 (DXVK strictPow).
            s += "float d3d_pow(float a, float b) { return b == 0.0 ? 1.0 : pow(abs(a), b); }\n";
            for (int n = 2; n <= 4; n++)
            {
                const std::string t = VecType(n);
                s += t + " d3d_pow(" + t + " a, " + t + " b) { return mix(pow(abs(a), b), " + t + "(1.0), equal(b, " +
                     t + "(0.0))); }\n";
            }
        }
        return s;
    }

    void AssembleVertexIo(std::string& h, std::string& globals, std::string& post)
    {
        // Inputs (only the ones read)
        std::vector<DxsoVertexInput> ins;
        if (m_inRel)
            for (const Semantic& s : m_inDcl)
                m_inUsed |= 1u << s.reg;
        for (const Semantic& s : m_inDcl)
        {
            if (!(m_inUsed & (1u << s.reg)))
                continue;
            bool dup = false;
            for (const DxsoVertexInput& v : ins)
                dup |= v.reg == s.reg;
            if (dup)
                continue;
            ins.push_back({s.reg, s.usage, s.index});
        }
        std::sort(ins.begin(), ins.end(), [](const DxsoVertexInput& a, const DxsoVertexInput& b) { return a.reg < b.reg; });
        m_info.vsInputs = ins;
        for (const DxsoVertexInput& v : ins)
            h += "layout(location = " + Str(v.reg) + ") in vec4 v" + Str(v.reg) + ";  // " +
                 kUsageNames[v.usage & 15] + Str(v.usageIndex) + "\n";
        if (!ins.empty())
            h += "\n";

        for (uint32_t i = 0; i < 8; i++)
            h += "layout(location = " + Str(kLocTexcoord0 + i) + ") out vec4 out_T" + Str(i) + ";\n";
        h += "layout(location = " + Str(kLocColor0) + ") out vec4 out_C0;\n";
        h += "layout(location = " + Str(kLocColor0 + 1) + ") out vec4 out_C1;\n";
        h += "layout(location = " + Str(kLocFog) + ") out float out_Fog;\n";
        h += "out float gl_ClipDistance[6];\n";
        h += "invariant gl_Position;\n\n";

        std::string v[kNumVaryings];
        for (uint32_t i = 0; i < 8; i++)
            v[i] = "vec4(0.0)";
        v[kLocColor0] = "vec4(1.0)";
        v[kLocColor0 + 1] = "vec4(0.0)";
        v[kLocFog] = "1.0";
        std::string pos = "vec4(0.0)", psize;
        uint32_t written = 0;

        if (m_major < 3)
        {
            if (m_oPos)
                globals += "vec4 oPos = vec4(0.0);\n", pos = "oPos";
            for (uint32_t i = 0; i < 8; i++)
                if (m_vsOutWritten & (1u << i))
                    globals += "vec4 oT" + Str(i) + " = vec4(0.0);\n", v[i] = "oT" + Str(i);
            for (uint32_t i = 0; i < 2; i++)
                if (m_vsOutWritten & (1u << (kLocColor0 + i)))
                    globals += "vec4 oD" + Str(i) + " = vec4(0.0);\n",
                        v[kLocColor0 + i] = "clamp(oD" + Str(i) + ", 0.0, 1.0)";
            if (m_vsOutWritten & (1u << kLocFog))
                globals += "float oFog = 1.0;\n", v[kLocFog] = "oFog";
            if (m_oPts)
                globals += "float oPts = 0.0;\n", psize = "oPts";
            written = m_vsOutWritten;
        }
        else
        {
            if (m_outRel)
                globals += "vec4 o[12] = vec4[12](" + [] {
                    std::string z;
                    for (int i = 0; i < 12; i++)
                        z += i ? ", vec4(0.0)" : "vec4(0.0)";
                    return z;
                }() + ");\n";
            else
                for (uint32_t r = 0; r < 12; r++)
                    if (m_oRegWritten & (1u << r))
                        globals += "vec4 o" + Str(r) + " = vec4(0.0);\n";
            std::string partial[kNumVaryings];
            for (const Semantic& s : m_outDcl)
            {
                const std::string reg = (m_outRel ? "o[" + Str(s.reg) + "]" : "o" + Str(s.reg));
                const bool written_ = (m_oRegWritten >> s.reg) & 1;
                uint32_t shared = 0;
                for (const Semantic& o : m_outDcl)
                    shared += o.reg == s.reg;
                const uint32_t mask = s.mask ? s.mask : 0xF;
                const char first = "xyzw"[mask & 1 ? 0 : mask & 2 ? 1 : mask & 4 ? 2 : 3];
                int loc = -1;
                if (s.usage == UsagePosition && s.index == 0)
                {
                    if (written_)
                        pos = reg;
                    continue;
                }
                if (s.usage == UsagePSize)
                {
                    if (written_)
                        psize = reg + "." + first;
                    continue;
                }
                if (s.usage == UsageTexcoord && s.index < 8)
                    loc = int(kLocTexcoord0 + s.index);
                else if (s.usage == UsageColor && s.index < 2)
                    loc = int(kLocColor0 + s.index);
                else if (s.usage == UsageFog && s.index == 0)
                    loc = int(kLocFog);
                if (loc < 0)
                    Fail("unsupported vs_3_0 output semantic %s (o%u)", SemName(s).c_str(), s.reg);
                if (!written_)
                    continue;
                written |= 1u << loc;
                if (loc == int(kLocFog))
                    v[loc] = reg + "." + first;
                else if (shared == 1 || mask == 0xF)
                    v[loc] = reg;
                else
                    partial[loc] += "    out_" + std::string(loc < 8 ? "T" + Str(loc) : "C" + Str(loc - 8)) + "." +
                                    MaskStr(mask) + " = " + reg + "." + MaskStr(mask) + ";\n";
            }
            for (uint32_t i = 0; i < kNumVaryings - 1; i++)
                if (!partial[i].empty())
                    v[i] = "vec4(0.0)";
            post += "    gl_Position = " + pos + ";\n";
            for (uint32_t i = 0; i < kNumVaryings; i++)
            {
                post += "    " + VaryingName(i) + " = " + v[i] + ";\n";
                post += partial[i];
            }
            if (!psize.empty())
                post += "    gl_PointSize = " + psize + ";\n";
            post += "    d3d_clip(gl_Position);\n";
            m_info.outputMask = written;
            return;
        }
        post += "    gl_Position = " + pos + ";\n";
        for (uint32_t i = 0; i < kNumVaryings; i++)
            post += "    " + VaryingName(i) + " = " + v[i] + ";\n";
        if (!psize.empty())
            post += "    gl_PointSize = " + psize + ";\n";
        post += "    d3d_clip(gl_Position);\n";
        m_info.outputMask = written;
    }

    static std::string VaryingName(uint32_t loc)
    {
        if (loc < 8)
            return "out_T" + Str(loc);
        if (loc < 10)
            return "out_C" + Str(loc - 8);
        return "out_Fog";
    }

    void AssemblePixelIo(std::string& h, std::string& globals, std::string& pre, std::string& post)
    {
        const bool fog = m_major < 3 && (m_oCWritten & 1);
        if (m_major < 3)
        {
            for (uint32_t i = 0; i < 8; i++)
                if (m_inUsed & (1u << i))
                    h += "layout(location = " + Str(kLocTexcoord0 + i) + ") " +
                         ((m_psInCentroid >> i) & 1 ? "centroid " : "") + "in vec4 " + (Ps1Legacy() ? "in_T" : "t") +
                         Str(i) + ";\n";
            for (uint32_t i = 0; i < 2; i++)
                if (m_inUsed & (1u << (8 + i)))
                    h += "layout(location = " + Str(kLocColor0 + i) + ") centroid in vec4 v" + Str(i) + ";\n";
        }
        else
        {
            // ps_3_0: inputs by semantic, copied into the v# registers at the start of main.
            bool fogIn = false;
            uint32_t declared = 0;
            for (const Semantic& s : m_inDcl)
            {
                if (m_inRel)
                    m_inUsed |= 1u << s.reg;
                if (!(m_inUsed & (1u << s.reg)))
                    continue;
                uint32_t shared = 0;
                for (const Semantic& o : m_inDcl)
                    shared += o.reg == s.reg;
                const uint32_t mask = s.mask ? s.mask : 0xF;
                std::string name;
                int loc = -1;
                if (s.usage == UsageTexcoord && s.index < 8)
                    loc = int(kLocTexcoord0 + s.index), name = "in_T" + Str(s.index);
                else if (s.usage == UsageColor && s.index < 2)
                    loc = int(kLocColor0 + s.index), name = "in_C" + Str(s.index);
                else if (s.usage == UsageFog && s.index == 0)
                    loc = int(kLocFog), name = "in_Fog";
                if (loc < 0)
                    Fail("unsupported ps_3_0 input semantic %s (v%u)", SemName(s).c_str(), s.reg);
                const std::string reg = "v" + Str(s.reg);
                if (loc == int(kLocFog))
                {
                    fogIn = true;
                    const char first = "xyzw"[mask & 1 ? 0 : mask & 2 ? 1 : mask & 4 ? 2 : 3];
                    pre += "    " + reg + "." + first + " = in_Fog;\n";
                    continue;
                }
                if (!(declared & (1u << loc)))
                {
                    declared |= 1u << loc;
                    const bool centroid = s.centroid || s.usage == UsageColor;
                    h += "layout(location = " + Str(loc) + ") " + (centroid ? "centroid " : "") + "in vec4 " + name +
                         ";\n";
                }
                if (shared == 1)
                    pre += "    " + reg + " = " + name + ";\n";
                else
                    pre += "    " + reg + "." + MaskStr(mask) + " = " + name + "." + MaskStr(mask) + ";\n";
            }
            if (fogIn)
                h += "layout(location = " + Str(kLocFog) + ") in float in_Fog;\n";
            for (uint32_t r = 0; r < 16; r++)
                if (m_inUsed & (1u << r))
                    globals += "vec4 v" + Str(r) + " = vec4(0.0);\n";
        }
        if (fog)
            h += "layout(location = " + Str(kLocFog) + ") in float in_Fog;\n";

        std::string init;
        for (uint32_t i = 0; i < 4; i++)
        {
            if (!(m_oCWritten & (1u << i)))
                continue;
            h += "layout(location = " + Str(i) + ") out vec4 oC" + Str(i) + ";\n";
            init += "    oC" + Str(i) + " = vec4(0.0);\n";
        }
        pre = init + pre;
        h += "\n";
        m_info.outputMask = m_oCWritten;
        m_info.writesDepth = m_oDepth;

        if (m_oDepth)
            globals += "float oDepth = 0.0;\n", pre += "    oDepth = gl_FragCoord.z;\n";
        if (m_vPos)
            globals += "vec4 vPos = vec4(0.0);\n", pre += "    vPos = vec4(gl_FragCoord.xy - 0.5, gl_FragCoord.zw);\n";
        if (m_vFace)
            globals += "vec4 vFace = vec4(0.0);\n", pre += "    vFace = vec4(gl_FrontFacing ? 1.0 : -1.0);\n";
        if (m_killed)
            globals += "bool d3d_killed = false;\n";

        if (m_major == 1)
            post += "    oC0 = r0;\n";
        if (m_killed)
            post += "    if (d3d_killed) discard;\n";
        if (fog)
            post += "    oC0 = d3d_fog(oC0, in_Fog, gl_FragCoord.z / gl_FragCoord.w);\n";
        if (m_oCWritten & 1)
            post += "    d3d_alpha_test(oC0.a);\n";
        if (m_oDepth)
            post += "    gl_FragDepth = clamp(oDepth, 0.0, 1.0);\n";
    }
};

}  // namespace

size_t DxsoLength(const uint32_t* code, size_t maxDwords)
{
    try
    {
        Program p;
        Decoder(code, maxDwords).Decode(p);
        return p.lengthDwords;
    }
    catch (const std::exception&)
    {
        return 0;
    }
}

bool TranslateDxso(const uint32_t* code, size_t maxDwords, const DxsoOptions& options, std::string& glsl,
                   DxsoShaderInfo& info, std::string& error)
{
    info = DxsoShaderInfo();
    glsl.clear();
    error.clear();
    try
    {
        Program p;
        Decoder(code, maxDwords).Decode(p);
        glsl = Translator(p, options, info).Translate();
        return true;
    }
    catch (const std::exception& e)
    {
        error = e.what();
        glsl.clear();
        return false;
    }
}

bool DxsoDisassemble(const uint32_t* code, size_t maxDwords, std::string& text, std::string& error)
{
    text.clear();
    error.clear();
    try
    {
        Program p;
        Decoder(code, maxDwords).Decode(p);
        text = VersionText(p) + "\n";
        for (const Instr& in : p.instrs)
            text += DisasmInstr(p, in) + "\n";
        return true;
    }
    catch (const std::exception& e)
    {
        error = e.what();
        return false;
    }
}

}  // namespace vk
}  // namespace rhi
