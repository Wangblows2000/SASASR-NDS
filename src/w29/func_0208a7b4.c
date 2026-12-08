#include <nitro/types.h>
#include <w29/mb37c.h>

#pragma thumb on

void func_0208a7b4(u16 aid) {
    if (func_020d1334(aid, 2) == 0) {
        u16 mask = ~(1 << aid);
        u32 e = func_020d83fc();
        data_0212037c->f2 &= mask;
        data_0212037c->f4 &= mask;
        data_0212037c->f6 &= mask;
        data_0212037c->f8 &= mask;
        data_0212037c->fa &= mask;
        data_0212037c->fc &= mask;
        func_020d8410(e);
        func_020d4270(aid);
    } else {
        u32 e = func_020d83fc();
        s32 bit = 1 << aid;
        data_0212037c->f6 &= (u16)~bit;
        data_0212037c->f8 |= (u16)bit;
        func_020d8410(e);
    }
}

#pragma thumb reset
