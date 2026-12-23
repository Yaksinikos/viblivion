// deko3d backend: Vulkan GLSL to uam's GLSL in one pass (runs on the Switch).
#include "RHI/Deko3d/DkGlsl.h"

#include <stdlib.h>
#include <string.h>

#include <vector>

namespace rhi
{
namespace dk
{

namespace
{

// VkShaderInterface.h's sampler bindings; they become texture slot n.
const long kVkPSSampler0 = 16;
const long kVkVSSampler0 = 32;

bool IsIdent(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_'; }

bool IsSpace(char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }

std::string Trim(const std::string& k, size_t uiBegin, size_t uiEnd)
{
    while (uiBegin < uiEnd && IsSpace(k[uiBegin]))
        uiBegin++;
    while (uiEnd > uiBegin && IsSpace(k[uiEnd - 1]))
        uiEnd--;
    return k.substr(uiBegin, uiEnd - uiBegin);
}

struct Qualifier
{
    std::string kName, kValue;  // kValue empty: no "= value"
};

bool ParseInt(const std::string& k, long& iOut)
{
    if (k.empty())
        return false;
    char* pEnd = nullptr;
    iOut = strtol(k.c_str(), &pEnd, 0);
    return *pEnd == '\0';
}

// s[uiAt..] follows "layout". True if rewritten into kOut, uiNext past it.
bool RewriteLayout(const std::string& s, size_t uiAt, std::string& kOut, size_t& uiNext)
{
    size_t i = uiAt;
    while (i < s.size() && IsSpace(s[i]))
        i++;
    if (i >= s.size() || s[i] != '(')
        return false;
    size_t uiClose = s.find(')', i);
    if (uiClose == std::string::npos)
        return false;

    std::vector<Qualifier> kItems;
    bool bSet = false, bConstantId = false;
    long iSet = -1;
    for (size_t b = i + 1; b <= uiClose;)
    {
        size_t e = s.find(',', b);
        if (e == std::string::npos || e > uiClose)
            e = uiClose;
        size_t uiEq = s.find('=', b);
        Qualifier q;
        if (uiEq != std::string::npos && uiEq < e)
        {
            q.kName = Trim(s, b, uiEq);
            q.kValue = Trim(s, uiEq + 1, e);
        }
        else
            q.kName = Trim(s, b, e);
        b = e + 1;
        if (q.kName == "set")
        {
            bSet = true;
            if (!ParseInt(q.kValue, iSet))
                iSet = -1;
            continue;
        }
        if (q.kName == "constant_id")
        {
            bConstantId = true;
            continue;
        }
        if (!q.kName.empty())
            kItems.push_back(q);
    }
    if (!bSet && !bConstantId)
        return false;

    if (iSet == 0)
        for (Qualifier& q : kItems)
        {
            long iBinding;
            if (q.kName == "binding" && ParseInt(q.kValue, iBinding) && iBinding >= kVkPSSampler0)
                q.kValue = std::to_string(iBinding - (iBinding >= kVkVSSampler0 ? kVkVSSampler0 : kVkPSSampler0));
        }

    uiNext = uiClose + 1;
    if (!kItems.empty())
    {
        kOut += "layout(";
        for (size_t n = 0; n < kItems.size(); n++)
        {
            if (n)
                kOut += ", ";
            kOut += kItems[n].kName;
            if (!kItems[n].kValue.empty())
                kOut += " = " + kItems[n].kValue;
        }
        kOut += ")";
        return true;
    }

    while (uiNext < s.size() && (s[uiNext] == ' ' || s[uiNext] == '\t'))
        uiNext++;
    if (!bConstantId)
        return true;
    // d3d_alpha_on becomes 0: the alpha test runs in hardware.
    size_t uiSemi = s.find(';', uiNext);
    size_t uiEq = s.find('=', uiNext);
    if (uiSemi == std::string::npos || uiEq == std::string::npos || uiEq > uiSemi)
        return true;
    size_t uiNameEnd = uiEq;
    while (uiNameEnd > uiNext && IsSpace(s[uiNameEnd - 1]))
        uiNameEnd--;
    size_t uiName = uiNameEnd;
    while (uiName > uiNext && IsIdent(s[uiName - 1]))
        uiName--;
    if (s.compare(uiName, uiNameEnd - uiName, "d3d_alpha_on") == 0)
    {
        kOut.append(s, uiNext, uiEq + 1 - uiNext);
        kOut += " 0;";
        uiNext = uiSemi + 1;
    }
    return true;
}

// Maxwell clips on unwritten clip distances too: write 1.0 to all 8.
void WriteAllClipDistances(std::string& s)
{
    if (s.find("gl_Position") == std::string::npos)
        return;
    const char kDecl6[] = "out float gl_ClipDistance[6];";
    size_t uiDecl = s.find(kDecl6);
    const char* pWrites;
    if (uiDecl != std::string::npos)
    {
        s.replace(uiDecl, sizeof(kDecl6) - 1, "out float gl_ClipDistance[8];");
        pWrites = "\n    gl_ClipDistance[6] = 1.0;\n    gl_ClipDistance[7] = 1.0;";
    }
    else if (s.find("gl_ClipDistance") == std::string::npos)
    {
        size_t uiMain = s.find("void main(");
        if (uiMain == std::string::npos)
            return;
        s.insert(uiMain, "out float gl_ClipDistance[8];\n");
        pWrites = "\n    for (int i = 0; i < 8; i++)\n        gl_ClipDistance[i] = 1.0;";
    }
    else
        return;
    size_t uiMain = s.find("void main(");
    size_t uiBrace = uiMain == std::string::npos ? uiMain : s.find('{', uiMain);
    if (uiBrace != std::string::npos)
        s.insert(uiBrace + 1, pWrites);
}

// deko3d enables VertexProgramPointSize: write D3D9's default, 1.0.
void WritePointSize(std::string& s)
{
    if (s.find("gl_Position") == std::string::npos || s.find("gl_PointSize") != std::string::npos)
        return;
    size_t uiMain = s.find("void main(");
    size_t uiBrace = uiMain == std::string::npos ? uiMain : s.find('{', uiMain);
    if (uiBrace != std::string::npos)
        s.insert(uiBrace + 1, "\n    gl_PointSize = 1.0;");
}

}  // namespace

std::string RewriteForUam(const std::string& s)
{
    std::string kOut;
    kOut.reserve(s.size());
    size_t i = 0;
    const size_t n = s.size();
    while (i < n)
    {
        const char c = s[i];
        if (c == '/' && i + 1 < n && (s[i + 1] == '/' || s[i + 1] == '*'))
        {
            size_t e = s[i + 1] == '/' ? s.find('\n', i) : s.find("*/", i + 2);
            e = e == std::string::npos ? n : e + (s[i + 1] == '/' ? 0 : 2);
            kOut.append(s, i, e - i);
            i = e;
            continue;
        }
        if (IsIdent(c))
        {
            size_t e = i;
            while (e < n && IsIdent(s[e]))
                e++;
            size_t uiNext;
            if (e - i == 6 && s.compare(i, 6, "layout") == 0 && RewriteLayout(s, e, kOut, uiNext))
                i = uiNext;
            else
            {
                kOut.append(s, i, e - i);
                i = e;
            }
            continue;
        }
        kOut += c;
        i++;
    }
    WriteAllClipDistances(kOut);
    WritePointSize(kOut);
    return kOut;
}

const char* GammaPixelGlsl()
{
    return "#version 450\n"
           "layout(binding = 0) uniform sampler2D src;\n"
           "layout(binding = 4, std140) uniform Gamma { vec4 xf; vec4 lut[256]; } g;\n"
           "layout(location = 0) out vec4 o;\n"
           "void main() {\n"
           "    vec4 c = texture(src, gl_FragCoord.xy * g.xf.xy + g.xf.zw);\n"
           "    ivec3 i = ivec3(clamp(c.rgb, 0.0, 1.0) * 255.0 + 0.5);\n"
           "    o = vec4(g.lut[i.r].r, g.lut[i.g].g, g.lut[i.b].b, c.a);\n"
           "}\n";
}

const char* BlitPixelGlsl()
{
    return "#version 450\n"
           "layout(binding = 0) uniform sampler2D src;\n"
           "layout(binding = 4, std140) uniform Blit { vec4 xf; } g;\n"
           "layout(location = 0) out vec4 o;\n"
           "void main() { o = textureLod(src, gl_FragCoord.xy * g.xf.xy + g.xf.zw, 0.0); }\n";
}

uint64_t ShaderKey(const std::string& kUamGlsl, bool bPixel)
{
    uint64_t h = 0xcbf29ce484222325ull;
    for (unsigned char c : kUamGlsl)
    {
        h ^= c;
        h *= 0x100000001b3ull;
    }
    return (h & ~1ull) | (bPixel ? 1u : 0u);
}

}  // namespace dk
}  // namespace rhi
