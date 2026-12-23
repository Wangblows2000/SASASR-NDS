#include <nitro/types.h>

#pragma thumb on

u32 OS_GetDTCMAddress(void);
void Mtx33_FromEuler(void);

static inline BOOL outItcm_020ca258(u32 a, u32 len) {
    BOOL r = TRUE;
    if (a + len > (u32)Mtx33_FromEuler && a < 0x02000000) {
        r = FALSE;
    }
    return r;
}

static inline BOOL outDtcm_020ca258(u32 a, u32 len) {
    BOOL r = TRUE;
    if (a + len > OS_GetDTCMAddress() && a < OS_GetDTCMAddress() + 0x4000) {
        r = FALSE;
    }
    return r;
}

BOOL CARDi_IsRomDmaAvailable(u32 dma, u32 src, u32 dst, u32 len) {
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
