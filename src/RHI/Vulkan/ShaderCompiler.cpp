// GLSL -> SPIR-V through shaderc's C API, loaded at run time, with a content-addressed SPIR-V disk cache.
#include "ShaderCompiler.h"

#include <shaderc/shaderc.h>
#include <string.h>

#include <atomic>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <thread>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#elif defined(VIBLIVION_GLSLANG)
#include "ShadercGlslang.h"
#else
#include <dlfcn.h>
#include <limits.h>
#include <stdlib.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif
#include <unistd.h>
#endif

namespace rhi
{
namespace vk
{
namespace
{

// Bump when the compile options (or anything else that changes the SPIR-V for a given GLSL text) change.
const char kCacheSalt[] = "tes4-shaderc-v1|vulkan1.1|spirv1.3|O|main";

// --- tiny dynamic library shim -----------------------------------------------------------------------------------
#ifdef _WIN32
const char* const kLibNames[] = {"shaderc_shared.dll"};

void* OpenLib(const char* path) { return LoadLibraryA(path); }
void* LibSym(void* lib, const char* name) { return reinterpret_cast<void*>(GetProcAddress(HMODULE(lib), name)); }
void CloseLib(void* lib) { FreeLibrary(HMODULE(lib)); }

std::string ExeDir()
{
    char buf[1024];
    const DWORD n = GetModuleFileNameA(nullptr, buf, sizeof(buf));
    if (n == 0 || n >= sizeof(buf))
        return std::string();
    std::string s(buf, n);
    const size_t slash = s.find_last_of("\\/");
    return slash == std::string::npos ? std::string() : s.substr(0, slash + 1);
}
#elif defined(VIBLIVION_GLSLANG)
const char* const kLibNames[] = {"glslang (static)"};

// Linked in: the "library" is a non-null token and symbols resolve to ShadercGlslang.cpp.
void* OpenLib(const char*) { return (void*)1; }
void* LibSym(void*, const char* name)
{
    namespace g = glslang_shaderc;
    static const struct { const char* name; void* fn; } kSyms[] = {
        {"shaderc_compiler_initialize", (void*)g::compiler_initialize},
        {"shaderc_compiler_release", (void*)g::compiler_release},
        {"shaderc_compile_options_initialize", (void*)g::compile_options_initialize},
        {"shaderc_compile_options_release", (void*)g::compile_options_release},
        {"shaderc_compile_options_set_target_env", (void*)g::compile_options_set_target_env},
        {"shaderc_compile_options_set_target_spirv", (void*)g::compile_options_set_target_spirv},
        {"shaderc_compile_options_set_optimization_level", (void*)g::compile_options_set_optimization_level},
        {"shaderc_compile_into_spv", (void*)g::compile_into_spv},
        {"shaderc_result_release", (void*)g::result_release},
        {"shaderc_result_get_length", (void*)g::result_get_length},
        {"shaderc_result_get_bytes", (void*)g::result_get_bytes},
        {"shaderc_result_get_compilation_status", (void*)g::result_get_compilation_status},
        {"shaderc_result_get_error_message", (void*)g::result_get_error_message},
    };
    for (const auto& s : kSyms)
        if (!strcmp(s.name, name))
            return s.fn;
    return nullptr;
}
void CloseLib(void*) {}

// OpenLib ignores the path.
std::string ExeDir() { return "./"; }
#else
#ifdef __APPLE__
const char* const kLibNames[] = {"libshaderc_shared.1.dylib", "libshaderc_shared.dylib"};
#else
const char* const kLibNames[] = {"libshaderc_shared.so", "libshaderc_shared.so.1", "libshaderc.so.1"};   // last: Debian/Ubuntu
#endif

void* OpenLib(const char* path) { return dlopen(path, RTLD_NOW | RTLD_LOCAL); }
void* LibSym(void* lib, const char* name) { return dlsym(lib, name); }
void CloseLib(void* lib) { dlclose(lib); }

std::string ExeDir()
{
    char buf[1024];
#ifdef __APPLE__
    char raw[1024];
    uint32_t len = sizeof(raw);
    if (_NSGetExecutablePath(raw, &len) || !realpath(raw, buf))
        return std::string();
    std::string s(buf);
#else
    const ssize_t n = readlink("/proc/self/exe", buf, sizeof(buf));
    if (n <= 0 || size_t(n) >= sizeof(buf))
        return std::string();
    std::string s(buf, size_t(n));
#endif
    const size_t slash = s.find_last_of('/');
    return slash == std::string::npos ? std::string() : s.substr(0, slash + 1);
}
#endif

// 128-bit content hash: two independent 64-bit FNV-1a style streams.
struct Hash128
{
    uint64_t a = 0xcbf29ce484222325ull, b = 0x84222325cbf29ce4ull;

    void Add(const void* data, size_t size)
    {
        const unsigned char* p = static_cast<const unsigned char*>(data);
        for (size_t i = 0; i < size; i++)
        {
            a = (a ^ p[i]) * 0x100000001b3ull;
            b = (b ^ p[i]) * 0x00000100000001b3ull + 0x9e3779b97f4a7c15ull;
            b ^= b >> 29;
        }
    }

    std::string Hex() const
    {
        static const char digits[] = "0123456789abcdef";
        std::string s(32, '0');
        for (int i = 0; i < 16; i++)
        {
            s[15 - i] = digits[(a >> (4 * i)) & 15];
            s[31 - i] = digits[(b >> (4 * i)) & 15];
        }
        return s;
    }
};

bool ReadSpirv(const std::filesystem::path& path, std::vector<uint32_t>& spirv)
{
    std::ifstream f(path, std::ios::binary | std::ios::ate);
    if (!f)
        return false;
    const std::streamoff size = f.tellg();
    if (size < 20 || size % 4 != 0)
        return false;
    spirv.resize(size_t(size) / 4);
    f.seekg(0);
    if (!f.read(reinterpret_cast<char*>(spirv.data()), size) || spirv[0] != 0x07230203u)
    {
        spirv.clear();
        return false;
    }
    return true;
}

}  // namespace

struct ShaderCompiler::Impl
{
    void* lib = nullptr;
    shaderc_compiler_t compiler = nullptr;
    shaderc_compile_options_t options = nullptr;
    std::filesystem::path cacheDir;
    std::filesystem::path shippedDir;  // read-only, generated at build time (toolchain/tools/shader_precompile)
    std::atomic<uint32_t> tempCounter{0};
    std::atomic<uint64_t> cacheBytes{0};
    uint64_t cacheLimit = 0;  // 0 = unlimited

    decltype(&shaderc_compiler_initialize) compilerInitialize = nullptr;
    decltype(&shaderc_compiler_release) compilerRelease = nullptr;
    decltype(&shaderc_compile_options_initialize) optionsInitialize = nullptr;
    decltype(&shaderc_compile_options_release) optionsRelease = nullptr;
    decltype(&shaderc_compile_options_set_target_env) setTargetEnv = nullptr;
    decltype(&shaderc_compile_options_set_target_spirv) setTargetSpirv = nullptr;
    decltype(&shaderc_compile_options_set_optimization_level) setOptimizationLevel = nullptr;
    decltype(&shaderc_compile_into_spv) compileIntoSpv = nullptr;
    decltype(&shaderc_result_release) resultRelease = nullptr;
    decltype(&shaderc_result_get_length) resultGetLength = nullptr;
    decltype(&shaderc_result_get_bytes) resultGetBytes = nullptr;
    decltype(&shaderc_result_get_compilation_status) resultGetStatus = nullptr;
    decltype(&shaderc_result_get_error_message) resultGetErrorMessage = nullptr;

    template <typename T> bool Load(T& fn, const char* name)
    {
        fn = reinterpret_cast<T>(LibSym(lib, name));
        return fn != nullptr;
    }

    void WriteCache(const std::filesystem::path& path, const std::vector<uint32_t>& spirv)
    {
        if (cacheLimit && cacheBytes + spirv.size() * 4 > cacheLimit)
            return;
        cacheBytes += spirv.size() * 4;
        // Write to a unique temporary file, then rename over the final name so readers never see a partial file
        // and concurrent writers of the same content are harmless.
        std::error_code ec;
        const std::filesystem::path tmp =
            path.string() + ".tmp" + std::to_string(std::hash<std::thread::id>()(std::this_thread::get_id()) % 100000) +
            "_" + std::to_string(tempCounter++);
        {
            std::ofstream f(tmp, std::ios::binary | std::ios::trunc);
            if (!f)
                return;
            f.write(reinterpret_cast<const char*>(spirv.data()), std::streamsize(spirv.size() * 4));
            if (!f)
            {
                f.close();
                std::filesystem::remove(tmp, ec);
                return;
            }
        }
        std::filesystem::rename(tmp, path, ec);
        if (ec)
            std::filesystem::remove(tmp, ec);
    }
};

ShaderCompiler::ShaderCompiler() : m_pImpl(new Impl) {}

ShaderCompiler::~ShaderCompiler()
{
    Shutdown();
    delete m_pImpl;
}

bool ShaderCompiler::Init(const char* cacheDir, std::string& error)
{
    Shutdown();
    Impl& d = *m_pImpl;
    const std::string exeDir = ExeDir();
    for (const char* name : kLibNames)
    {
        if (!d.lib && !exeDir.empty())
            d.lib = OpenLib((exeDir + name).c_str());
        if (!d.lib)
            d.lib = OpenLib(name);
    }
    if (!d.lib)
    {
        error = std::string("could not load ") + kLibNames[0];
        return false;
    }
    const bool ok = d.Load(d.compilerInitialize, "shaderc_compiler_initialize") &&
                    d.Load(d.compilerRelease, "shaderc_compiler_release") &&
                    d.Load(d.optionsInitialize, "shaderc_compile_options_initialize") &&
                    d.Load(d.optionsRelease, "shaderc_compile_options_release") &&
                    d.Load(d.setTargetEnv, "shaderc_compile_options_set_target_env") &&
                    d.Load(d.setTargetSpirv, "shaderc_compile_options_set_target_spirv") &&
                    d.Load(d.setOptimizationLevel, "shaderc_compile_options_set_optimization_level") &&
                    d.Load(d.compileIntoSpv, "shaderc_compile_into_spv") &&
                    d.Load(d.resultRelease, "shaderc_result_release") &&
                    d.Load(d.resultGetLength, "shaderc_result_get_length") &&
                    d.Load(d.resultGetBytes, "shaderc_result_get_bytes") &&
                    d.Load(d.resultGetStatus, "shaderc_result_get_compilation_status") &&
                    d.Load(d.resultGetErrorMessage, "shaderc_result_get_error_message");
    if (!ok)
    {
        error = "shaderc library is missing entry points";
        Shutdown();
        return false;
    }
    d.compiler = d.compilerInitialize();
    d.options = d.optionsInitialize();
    if (!d.compiler || !d.options)
    {
        error = "shaderc initialisation failed";
        Shutdown();
        return false;
    }
    d.setTargetEnv(d.options, shaderc_target_env_vulkan, shaderc_env_version_vulkan_1_1);
    d.setTargetSpirv(d.options, shaderc_spirv_version_1_3);
    d.setOptimizationLevel(d.options, shaderc_optimization_level_performance);

    std::error_code ecShipped;
    if (!exeDir.empty() && std::filesystem::is_directory(exeDir + "VkShaders", ecShipped))
        d.shippedDir = exeDir + "VkShaders";
    if (cacheDir && *cacheDir)
    {
        std::error_code ec;
        std::filesystem::create_directories(cacheDir, ec);
        if (std::filesystem::is_directory(cacheDir, ec))
        {
            d.cacheDir = cacheDir;
            uint64_t uiBytes = 0;
            for (const auto& e : std::filesystem::directory_iterator(d.cacheDir, ec))
                if (e.path().extension() == ".spv")
                    uiBytes += e.file_size(ec);
            d.cacheBytes = uiBytes;
        }
    }
    return true;
}

void ShaderCompiler::SetCacheLimit(uint64_t uiBytes)
{
    m_pImpl->cacheLimit = uiBytes;
}

void ShaderCompiler::Shutdown()
{
    Impl& d = *m_pImpl;
    if (d.options)
        d.optionsRelease(d.options);
    if (d.compiler)
        d.compilerRelease(d.compiler);
    if (d.lib)
        CloseLib(d.lib);
    d.options = nullptr;
    d.compiler = nullptr;
    d.lib = nullptr;
    d.cacheDir.clear();
    d.shippedDir.clear();
}

bool ShaderCompiler::Compile(const std::string& glsl, bool isPixel, const char* name, std::vector<uint32_t>& spirv,
                             std::string& log)
{
    Impl& d = *m_pImpl;
    spirv.clear();
    log.clear();
    if (!d.compiler)
    {
        log = "shader compiler not initialised";
        return false;
    }

    std::filesystem::path cachePath;
    if (!d.cacheDir.empty() || !d.shippedDir.empty())
    {
        Hash128 h;
        h.Add(kCacheSalt, sizeof(kCacheSalt));
        h.Add(isPixel ? "frag" : "vert", 4);
        h.Add(glsl.data(), glsl.size());
        const std::string kFile = h.Hex() + ".spv";
        if (!d.shippedDir.empty() && ReadSpirv(d.shippedDir / kFile, spirv))
            return true;
        if (!d.cacheDir.empty())
        {
            cachePath = d.cacheDir / kFile;
            if (ReadSpirv(cachePath, spirv))
                return true;
        }
    }

    // shaderc_compile_into_spv is safe to call concurrently on one compiler; the options object is only read.
    shaderc_compilation_result_t result =
        d.compileIntoSpv(d.compiler, glsl.data(), glsl.size(), isPixel ? shaderc_fragment_shader : shaderc_vertex_shader,
                         name && *name ? name : "shader", "main", d.options);
    if (!result)
    {
        log = "shaderc_compile_into_spv failed";
        return false;
    }
    const bool ok = d.resultGetStatus(result) == shaderc_compilation_status_success;
    const char* msg = d.resultGetErrorMessage(result);
    if (msg)
        log = msg;
    if (ok)
    {
        const size_t len = d.resultGetLength(result);
        spirv.resize(len / 4);
        memcpy(spirv.data(), d.resultGetBytes(result), spirv.size() * 4);
    }
    d.resultRelease(result);
    if (ok && !cachePath.empty())
        d.WriteCache(cachePath, spirv);
    return ok;
}

}  // namespace vk
}  // namespace rhi
