#include <nitro/types.h>

#pragma thumb on

void MI_CpuCopy(const void *src, void *dst, u32 n);

u32 WcmCpsifJoinFrame(void *ctx, u8 *dst, const void *src, u32 n, const void *src2, u32 n2) {
    s32 len2 = n2;
    MI_CpuCopy(src, dst, n);
    if (src2 != 0 && n2 != 0) {
        MI_CpuCopy(src2, dst + n, n2);
    }
    return n + len2;
}

#pragma thumb reset
