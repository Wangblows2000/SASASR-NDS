#include <nitro/types.h>
#include <w29/wm360.h>

#pragma thumb on

extern u8 data_020fdd30[];
s32 func_020e1324(const void *a, const void *b, u32 n);

s32 func_02088790(UnkEntry_w29_2a **out) {
    s32 n = 0;
    UnkEntry_w29_2a *base = data_02120360->f1300;
    s32 i;
    *out = base;
    for (i = 0; i < 20; i++) {
        if (func_020e1324(base[i].f20, data_020fdd30, 6) != 0) {
            n++;
        }
    }
    return n;
}

#pragma thumb reset
