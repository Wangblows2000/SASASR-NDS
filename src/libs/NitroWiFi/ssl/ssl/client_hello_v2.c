#include <nitro/types.h>

BOOL version_ok(u8 a, u8 b);
s32 select_method(u8 *p, s32 n, s32 sz);
void MI_CpuFill8(void *dst, u8 val, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 n);

#pragma thumb on
void client_hello_v2(u8 *ctx, u8 *p) {
    s32 hi, lo, a, n, off;
    u16 r;
    if (!version_ok(p[0], p[1]))
        return;
    hi = p[2] << 8;
    lo = p[3];
    r = select_method(p + 8, (hi + lo) / 3, 3);
    if (r == 0)
        return;
    *(u16 *)(ctx + 0x32) = r;
    a = (p[4] << 8) + p[5];
    n = (p[6] << 8) + p[7];
    ctx[0x30] = 0;
    off = hi + lo + 8; off += a;
    if (n >= 0x20) {
        MI_CpuCopy8(p + off, ctx + 0x34, 0x20);
    } else {
        MI_CpuFill8(ctx + 0x34, 0, 0x20 - n);
        MI_CpuCopy8(p + off, ctx + 0x54 - n, n);
    }
    ctx[0x455] = 1;
}
#pragma thumb reset
