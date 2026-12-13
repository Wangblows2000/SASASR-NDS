#include <nitro/types.h>

#pragma thumb on

s32 func_020aec2c(void *out, const char *host, s32 sz1, s32 sz2, s32 a4, s32 mode);

s32 func_020ad4f8(void *out, const char *host, s32 sz1, s32 sz2, s32 a4) {
    return func_020aec2c(out, host, sz1, sz2, a4, 0);
}

#pragma thumb reset
