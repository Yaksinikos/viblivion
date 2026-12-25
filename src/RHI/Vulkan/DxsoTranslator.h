// D3D9 shader bytecode (DXSO: vs_1_1..vs_3_0, ps_1_1..ps_3_0) to GLSL 4.50 for the Vulkan backend.
// The generated GLSL follows the binding/linking contract in VkShaderInterface.h; it is compiled to SPIR-V with
// ShaderCompiler.h. D3D9 semantics follow DXVK's dxso compiler (zlib licence, see VkShaderInterface.h).
#pragma once

#include <stddef.h>
#include <stdint.h>
#include <string>
#include <vector>

namespace rhi
{
namespace vk
{

enum class DxsoSamplerType : uint8_t
{
    None = 0,
    Tex2D,
    Cube,
    Volume,
};

struct DxsoOptions
{
    // ps_1_x has no sampler declarations: the texture type comes from what is bound at draw time.
    DxsoSamplerType ps1xSamplerTypes[4] = {DxsoSamplerType::Tex2D, DxsoSamplerType::Tex2D, DxsoSamplerType::Tex2D,
                                           DxsoSamplerType::Tex2D};
    // ps_1_x: bit n set = texture stage n has D3DTTFF_PROJECTED (tex/texld divide by the last coordinate).
    uint32_t ps1xProjectedMask = 0;
    // Samplers (bit n = s<n>) bound to a depth texture: sample with depth comparison (D3D9 hardware shadow maps).
    uint32_t shadowSamplerMask = 0;
    // D3D9 legacy multiply semantics (0 * anything = 0) for mul, mad, dp2add, dp3, dp4 and the matrix macros.
    bool legacyFloatMul = false;
    // cmp, cnd, slt and sge without ?: (deko3d: uam turns ?: into branches, which splits blocks and stops CSE).
    // Constant 0/1 results become a compare converted to float (-0.0 comes out as 0.0), others a mix() on a bool.
    bool flatSelects = false;
};

struct DxsoVertexInput
{
    uint32_t reg;         // v<reg>, also the GLSL location
    uint32_t usage;       // D3DDECLUSAGE
    uint32_t usageIndex;
};

struct DxsoShaderInfo
{
    bool isPixel = false;
    uint32_t major = 0, minor = 0;
    std::vector<DxsoVertexInput> vsInputs;  // vertex shaders only, sorted by reg
    // Pixel shaders: s0..s15. Vertex shaders: index n = D3DVERTEXTEXTURESAMPLER0 + n.
    DxsoSamplerType samplers[16] = {};
    uint32_t samplerMask = 0;
    // Float constants the shader reads: the GLSL block declares c[floatConstCount] (the full register file when
    // the shader uses relative addressing). Defined constants (def) are compiled in and not counted.
    uint32_t floatConstCount = 0;
    bool usesIntConsts = false;
    bool usesBoolConsts = false;
    // Vertex shaders: bit n = varying location n written by the shader. Pixel shaders: bit n = oC<n> written.
    uint32_t outputMask = 0;
    bool writesDepth = false;
    uint32_t instructionCount = 0;
};

// Number of DWORDs of the shader starting at code[0] (version token) up to and including the end token,
// or 0 if no end token is found within maxDwords.
size_t DxsoLength(const uint32_t* code, size_t maxDwords);

// Translates one shader. Returns false and fills error on unsupported or malformed input.
bool TranslateDxso(const uint32_t* code, size_t maxDwords, const DxsoOptions& options, std::string& glsl,
                   DxsoShaderInfo& info, std::string& error);

// Debug helper: D3D-style assembly listing, one instruction per line after a version line ("ps_2_x").
// Returns false and fills error on malformed input.
bool DxsoDisassemble(const uint32_t* code, size_t maxDwords, std::string& text, std::string& error);

}  // namespace vk
}  // namespace rhi
