#include <nitro/types.h>
#include <w47/wmwork.h>

#pragma thumb on

BOOL func_020d1334(u32 idx, u32 mode) {
    u16 b;
    u32 a;
    s32 e = func_020d83fc();
    switch (mode) {
    case 0:
        a = 10;
        b = 4;
        break;
    case 1:
        a = 10;
        b = 3;
        break;
    case 2:
        a = 14;
        b = 2;
        break;
    case 3:
        a = 7;
        b = 5;
        break;
    default:
        func_020d8410(e);
        return FALSE;
    }
    if (data_02129600 != NULL && func_020d1f88(idx)) {
        u32 i = idx - 1;
        u8 *w = data_02129600;
        if (a == ((u32 *)(w + 0x14e8))[i]) {
            ((u16 *)(w + 0x1754))[i] = b;
            func_020d8410(e);
            return TRUE;
        }
    }
    func_020d8410(e);
    return FALSE;
}

#pragma thumb reset
