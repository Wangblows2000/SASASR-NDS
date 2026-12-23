#include <nitro/types.h>

#pragma thumb on

s32 gti2CreateSocket(void *out, const char *host, s32 sz1, s32 sz2, s32 a4, s32 mode);

s32 gt2CreateSocket(void *out, const char *host, s32 sz1, s32 sz2, s32 a4) {
    return gti2CreateSocket(out, host, sz1, sz2, a4, 0);
}

#pragma thumb reset
