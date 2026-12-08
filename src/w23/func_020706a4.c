#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 lo : 4;
    u8 hi : 4;
} UnkBits_020706a4;

BOOL func_0206fac0(s32 mode);
u32 func_020707f4(u8 *o);
u32 func_020703b8(u8 *o);
void func_02070258(u32 st);

u32 func_020706a4(u8 *o, u32 st) {
    switch (st) {
    case 3:
        if (o[0xd12] != 0 || *(u16 *)(o + 0xd16) != 0) {
            if (func_0206fac0(1) == 1) {
                st = 4;
                break;
            }
            st = func_020707f4(o);
            break;
        }
        if (((UnkBits_020706a4 *)(o + 0xd0b))->hi < 1) {
            st = func_020703b8(o);
        } else {
            st = 6;
        }
        break;
    case 4:
        st = func_020707f4(o);
        break;
    case 5:
        if (((UnkBits_020706a4 *)(o + 0xd0b))->hi < 1) {
            st = func_020703b8(o);
        } else {
            st = 6;
        }
        break;
    }
    func_02070258(st);
    return st;
}

#pragma thumb reset
