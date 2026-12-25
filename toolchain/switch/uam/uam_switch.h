/* GLSL to DKSH at run time, on uam (devkitPro's deko3d shader compiler). */
#ifndef UAM_SWITCH_H
#define UAM_SWITCH_H

#include <stddef.h>

#ifdef __cplusplus
extern "C"
{
#endif

/* Pipeline stages, as uam --stage. */
enum
{
    UAM_STAGE_VERTEX = 0,
    UAM_STAGE_TESS_CTRL = 1,
    UAM_STAGE_TESS_EVAL = 2,
    UAM_STAGE_GEOMETRY = 3,
    UAM_STAGE_FRAGMENT = 4,
    UAM_STAGE_COMPUTE = 5,
};

enum
{
    UAM_OK = 0,
    UAM_ERR_ARGS = -1,
    UAM_ERR_COMPILE = -2,
    UAM_ERR_NOMEM = -3,
};

/* Free outputs with uam_free. Serialised; needs 512 KiB of stack, 15 MB heap. */
int uam_compile_dksh(const char* glsl, int stage, void** out_dksh, size_t* out_size, char** out_log);

void uam_free(void* p);

#ifdef __cplusplus
}
#endif

#endif
