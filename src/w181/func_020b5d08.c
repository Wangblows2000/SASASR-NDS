#include <nitro/types.h>

#pragma thumb on

void func_020d5368(const void *src, void *dst, u32 n);

u32 func_020b5d08(void *ctx, u8 *dst, const void *src, u32 n, const void *src2, u32 n2) {
    s32 len2 = n2;
    func_020d5368(src, dst, n);
    if (src2 != 0 && n2 != 0) {
        func_020d5368(src2, dst + n, n2);
    }
    return n + len2;
}

#pragma thumb reset
