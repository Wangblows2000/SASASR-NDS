#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 lo : 4;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
} UnkBits_02070e50;

s32 func_020b8c34(void);
void func_020710b0(u8 *o);
u64 func_020d7dd8(void);
u64 func_020e7ef4(u64 a, u64 b);

u32 func_02070e50(u8 *o) {
    if (func_020b8c34() != 0) {
        func_020710b0(o);
        if (((UnkBits_02070e50 *)(o + 0xd0c))->b4 == 1) {
            return 0xf;
        }
        return 0xd;
    }
    if (func_020e7ef4((func_020d7dd8() - *(u64 *)(o + 0xcb0)) << 6, 0x1ff6210) >= 10) {
        (o + o[0xd13] * 4)[0x444] = 1;
        return 0xb;
    }
    return 0xc;
}

#pragma thumb reset
