#include <nitro/types.h>

#pragma thumb on

u32 func_020d79fc(void);
void func_01ff8000(void);

static inline BOOL outItcm_020ca258(u32 a, u32 len) {
    BOOL r = TRUE;
    if (a + len > (u32)func_01ff8000 && a < 0x02000000) {
        r = FALSE;
    }
    return r;
}

static inline BOOL outDtcm_020ca258(u32 a, u32 len) {
    BOOL r = TRUE;
    if (a + len > func_020d79fc() && a < func_020d79fc() + 0x4000) {
        r = FALSE;
    }
    return r;
}

BOOL func_020ca258(u32 dma, u32 src, u32 dst, u32 len) {
    BOOL ret = FALSE;
    BOOL ok1 = FALSE;
    BOOL ok0 = FALSE;
    if (dma <= 3 && len != 0 && !(src & 0x1f) && outItcm_020ca258(src, len)) {
        ok0 = TRUE;
    }
    if (ok0 && outDtcm_020ca258(src, len)) {
        ok1 = TRUE;
    }
    if (ok1 && !((dst | len) & 0x1ff)) {
        ret = TRUE;
    }
    return ret;
}

#pragma thumb reset
