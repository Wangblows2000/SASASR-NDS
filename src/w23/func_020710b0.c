#include <nitro/types.h>

#pragma thumb on

u8 func_0206f318(u8 v);
u32 func_02071030(const u8 *p);
void func_020b8c60(u32 *addr, u32 *mask);

void func_020710b0(u8 *o) {
    if (o[0xd0d] < 6) {
        u32 off = func_0206f318(o[0xd0d]) << 8;
        u32 sum = o[off + 0xc8] + o[off + 0xc9] + o[off + 0xca] + o[off + 0xcb];
        if (o[off + 0xc0] == 0 && sum != 0) {
            u32 addr = func_02071030(o + off + 0xc8);
            u32 mask = func_02071030(o + off + 0xcc);
            func_020b8c60(&addr, &mask);
        }
    }
}

#pragma thumb reset
