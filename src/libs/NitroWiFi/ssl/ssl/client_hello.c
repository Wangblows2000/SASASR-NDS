#include <nitro/types.h>

BOOL version_ok(u8 a, u8 b);
s32 select_method(u8 *p, s32 n, s32 sz);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void find_session_from_id(u8 *ctx);

#pragma thumb on
void client_hello(u8 *ctx, u8 *p) {
    s32 len;
    s32 sz;
    u16 r;
    if (!version_ok(p[0], p[1]))
        return;
    sz = 0x20;
    MI_CpuCopy8(p + 2, ctx + 0x34, sz);
    len = p[0x22];
    p = p + 0x23;
    if (len != sz) {
        ctx[0x30] = 0;
    } else {
        MI_CpuCopy8(p, ctx + 0x74, sz);
        find_session_from_id(ctx);
    }
    p += len;
    r = select_method(p + 2, ((p[0] << 8) + p[1]) / 2, 2);
    *(u16 *)(ctx + 0x32) = r;
    if (r != 0)
        ctx[0x455] = 1;
}
#pragma thumb reset
