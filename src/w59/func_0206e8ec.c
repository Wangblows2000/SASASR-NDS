#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x15];
    u8 f15;
    u8 pad16[0x2c - 0x16];
    u16 f2c;
} UnkEnt_0206e8ec;

typedef struct {
    u8 lo : 2;
    u8 mode : 2;
    u8 hi : 4;
} UnkBits_0206e8ec;

u8 func_0206eac0(u8 *c);
void func_020d5174(void *dst, u32 v, u32 size);
BOOL func_0206ec38(u8 *c, u8 type, u8 *buf);

s32 func_0206e8ec(u8 *c)
{
    UnkEnt_0206e8ec *e = (UnkEnt_0206e8ec *)((c + 0x470) + c[0xd13] * 0xc0);

    c[0xd0d] = func_0206eac0(c);
    func_020d5174(c + 0xcb8, 0, 0x52);
    if (func_0206ec38(c, c[0xd0d], c + 0xcb8)) {
        ((UnkBits_0206e8ec *)(c + 0xd0b))->mode = 1;
        if (!((e->f2c >> 4) & 1)) {
            (c + 0x444)[c[0xd13] * 4] = 3;
            return 9;
        }
        if (c[0xd0d] == 6 && e->f15 == 0) {
            (c + 0x444)[c[0xd13] * 4] = 3;
            return 9;
        }
    } else {
        ((UnkBits_0206e8ec *)(c + 0xd0b))->mode = 0;
        if (((e->f2c >> 4) & 1) == 1) {
            (c + 0x444)[c[0xd13] * 4] = 3;
            return 9;
        }
    }
    c[0xd15] = 0;
    c[0xd14] = 0;
    return 8;
}
