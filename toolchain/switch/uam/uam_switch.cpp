#include "uam_switch.h"
#include "compiler_iface.h"

#include <mutex>

static std::mutex s_lock;

int uam_compile_dksh(const char* glsl, int stage, void** out_dksh, size_t* out_size, char** out_log)
{
    if (out_dksh)
        *out_dksh = nullptr;
    if (out_size)
        *out_size = 0;
    if (out_log)
        *out_log = nullptr;
    if (!glsl || !out_dksh || !out_size || stage < pipeline_stage_vertex || stage > pipeline_stage_compute)
        return UAM_ERR_ARGS;

    std::lock_guard<std::mutex> guard(s_lock);

    char* logBuf = nullptr;
    size_t logLen = 0;
    FILE* log = open_memstream(&logBuf, &logLen);
    uam_log_set(log); // NULL: stderr

    int rc;
    {
        DekoCompiler compiler{(pipeline_stage)stage};
        if (!compiler.CompileGlsl(glsl))
            rc = UAM_ERR_COMPILE;
        else
        {
            char* buf = nullptr;
            size_t len = 0;
            FILE* f = open_memstream(&buf, &len);
            rc = UAM_ERR_NOMEM;
            if (f)
            {
                compiler.OutputDksh(f);
                bool ok = !ferror(f);
                if (fclose(f) == 0 && ok && buf)
                {
                    *out_dksh = buf;
                    *out_size = len;
                    buf = nullptr;
                    rc = UAM_OK;
                }
                free(buf);
            }
        }
    }

    uam_log_set(nullptr);
    if (log)
    {
        fclose(log);
        if (out_log && logBuf && logLen)
            *out_log = logBuf;
        else
            free(logBuf);
    }
    return rc;
}

void uam_free(void* p) { free(p); }
