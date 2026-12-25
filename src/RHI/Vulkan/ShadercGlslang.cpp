// The part of shaderc's C API that ShaderCompiler.cpp calls, on glslang linked statically (VIBLIVION_GLSLANG: Linux
// and macOS release builds, which ship no shaderc). No SPIR-V optimiser: the driver's compiler optimises anyway.
#ifdef VIBLIVION_GLSLANG

#include "RHI/Vulkan/ShadercGlslang.h"

#include <glslang/Include/glslang_c_interface.h>
#include <glslang/Public/resource_limits_c.h>

#include <mutex>
#include <string>
#include <vector>

struct shaderc_compiler
{
};
struct shaderc_compile_options
{
    glslang_target_client_version_t eClient = GLSLANG_TARGET_VULKAN_1_1;
    glslang_target_language_version_t eSpirv = GLSLANG_TARGET_SPV_1_3;
};
struct shaderc_compilation_result
{
    std::vector<uint32_t> kSpirv;
    std::string kLog;
    shaderc_compilation_status eStatus = shaderc_compilation_status_compilation_error;
};

namespace rhi
{
namespace vk
{
namespace glslang_shaderc
{

static std::mutex s_kInitLock;
static int s_iCompilers;

shaderc_compiler_t compiler_initialize()
{
    std::lock_guard<std::mutex> l(s_kInitLock);
    if (s_iCompilers++ == 0)
        glslang_initialize_process();
    return new shaderc_compiler;
}

void compiler_release(shaderc_compiler_t p)
{
    std::lock_guard<std::mutex> l(s_kInitLock);
    delete p;
    if (--s_iCompilers == 0)
        glslang_finalize_process();
}

shaderc_compile_options_t compile_options_initialize() { return new shaderc_compile_options; }
void compile_options_release(shaderc_compile_options_t p) { delete p; }

void compile_options_set_target_env(shaderc_compile_options_t p, shaderc_target_env, uint32_t uiVersion)
{
    p->eClient = uiVersion >= shaderc_env_version_vulkan_1_3   ? GLSLANG_TARGET_VULKAN_1_3
                 : uiVersion >= shaderc_env_version_vulkan_1_2 ? GLSLANG_TARGET_VULKAN_1_2
                 : uiVersion >= shaderc_env_version_vulkan_1_1 ? GLSLANG_TARGET_VULKAN_1_1
                                                               : GLSLANG_TARGET_VULKAN_1_0;
}

void compile_options_set_target_spirv(shaderc_compile_options_t p, shaderc_spirv_version eVersion)
{
    p->eSpirv = (glslang_target_language_version_t)eVersion;   // both encode 1.x as 0x10x00
}

void compile_options_set_optimization_level(shaderc_compile_options_t, shaderc_optimization_level) {}

shaderc_compilation_result_t compile_into_spv(const shaderc_compiler_t, const char* pSource, size_t uiSize,
                                              shaderc_shader_kind eKind, const char*, const char*,
                                              const shaderc_compile_options_t pOptions)
{
    shaderc_compilation_result* r = new shaderc_compilation_result;
    const std::string kSource(pSource, uiSize);
    const glslang_stage_t eStage = eKind == shaderc_fragment_shader ? GLSLANG_STAGE_FRAGMENT : GLSLANG_STAGE_VERTEX;
    glslang_input_t kIn = {};
    kIn.language = GLSLANG_SOURCE_GLSL;
    kIn.stage = eStage;
    kIn.client = GLSLANG_CLIENT_VULKAN;
    kIn.client_version = pOptions->eClient;
    kIn.target_language = GLSLANG_TARGET_SPV;
    kIn.target_language_version = pOptions->eSpirv;
    kIn.code = kSource.c_str();
    kIn.default_version = 450;
    kIn.default_profile = GLSLANG_NO_PROFILE;
    kIn.messages = (glslang_messages_t)(GLSLANG_MSG_SPV_RULES_BIT | GLSLANG_MSG_VULKAN_RULES_BIT);
    kIn.resource = glslang_default_resource();
    glslang_shader_t* pShader = glslang_shader_create(&kIn);
    glslang_program_t* pProgram = 0;
    if (!glslang_shader_preprocess(pShader, &kIn) || !glslang_shader_parse(pShader, &kIn))
        r->kLog = glslang_shader_get_info_log(pShader);
    else
    {
        pProgram = glslang_program_create();
        glslang_program_add_shader(pProgram, pShader);
        if (!glslang_program_link(pProgram, kIn.messages))
            r->kLog = glslang_program_get_info_log(pProgram);
        else
        {
            glslang_program_SPIRV_generate(pProgram, eStage);
            r->kSpirv.resize(glslang_program_SPIRV_get_size(pProgram));
            glslang_program_SPIRV_get(pProgram, r->kSpirv.data());
            if (const char* pMsg = glslang_program_SPIRV_get_messages(pProgram))
                r->kLog = pMsg;
            r->eStatus = shaderc_compilation_status_success;
        }
    }
    if (pProgram)
        glslang_program_delete(pProgram);
    glslang_shader_delete(pShader);
    return r;
}

void result_release(shaderc_compilation_result_t r) { delete r; }
size_t result_get_length(const shaderc_compilation_result_t r) { return r->kSpirv.size() * 4; }
const char* result_get_bytes(const shaderc_compilation_result_t r) { return (const char*)r->kSpirv.data(); }
shaderc_compilation_status result_get_compilation_status(const shaderc_compilation_result_t r) { return r->eStatus; }
const char* result_get_error_message(const shaderc_compilation_result_t r) { return r->kLog.c_str(); }

}  // namespace glslang_shaderc
}  // namespace vk
}  // namespace rhi

#endif
