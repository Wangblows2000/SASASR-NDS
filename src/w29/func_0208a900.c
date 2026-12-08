#include <nitro/types.h>
#include <w29/mb37c.h>

#pragma thumb on

void func_0208abb4(s32 a);

void func_0208a900(void) {
    u16 pending = 0;
    u16 aid;
    for (aid = 1; aid < 16; aid++) {
        s32 bit = 1 << aid;
        if (data_0212037c->fa & bit) {
            if (func_020d1334(aid, 3) == 0) {
                u16 mask = ~bit;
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
                pending |= (u16)bit;
            }
        }
    }
    if (pending == 0) {
        func_0208abb4(7);
    } else {
        func_0208abb4(4);
    }
}

#pragma thumb reset
