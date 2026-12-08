#include <nitro/types.h>

#pragma thumb on

extern u8 data_020fac04[];
BOOL func_02074054(const void *p);
s32 func_020e1324(const void *a, const void *b, u32 n);
BOOL func_020740ac(const void *p);
void func_0207402c(s32 bits, u8 *out);
BOOL func_0207406c(const void *a, const void *b);

BOOL func_020747b0(u8 *c) {
    u8 mask[4];
    if (c[0xe7] == 0xff) {
        return TRUE;
    }
    if (c[0xe7] > 2) {
        return FALSE;
    }
    if (!func_02074054(c + 0x40)) {
        return FALSE;
    }
    if (func_020e1324(c + 0xc0, data_020fac04, 4) != 0) {
        if (!func_020740ac(c + 0xc4)) {
            return FALSE;
        }
        if (c[0xd0] > 0x20) {
            return FALSE;
        }
        func_0207402c(c[0xd0], mask);
        if (!func_0207406c(c + 0xc0, mask)) {
            return FALSE;
        }
    }
    if (func_020e1324(c + 0xc8, data_020fac04, 4) != 0) {
        if (!func_020740ac(c + 0xc8) && !func_020740ac(c + 0xcc)) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset
