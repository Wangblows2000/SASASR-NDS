#include <nitro/types.h>

BOOL func_020bd4c4(u8 a, u8 b);
s32 func_020bd484(u8 *p, s32 n, s32 sz);
void func_020d5208(const void *src, void *dst, u32 n);
void func_020bc860(u8 *ctx);

#pragma thumb on
void func_020bd55c(u8 *ctx, u8 *p) {
    s32 len;
    s32 sz;
    u16 r;
    if (!func_020bd4c4(p[0], p[1]))
        return;
    sz = 0x20;
    func_020d5208(p + 2, ctx + 0x34, sz);
    len = p[0x22];
    p = p + 0x23;
    if (len != sz) {
        ctx[0x30] = 0;
    } else {
        func_020d5208(p, ctx + 0x74, sz);
        func_020bc860(ctx);
    }
    p += len;
    r = func_020bd484(p + 2, ((p[0] << 8) + p[1]) / 2, 2);
    *(u16 *)(ctx + 0x32) = r;
    if (r != 0)
        ctx[0x455] = 1;
}
#pragma thumb reset
