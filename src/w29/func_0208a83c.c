#include <nitro/types.h>
#include <w29/mb37c.h>

#pragma thumb on

void func_0208abb4(s32 a);
void func_0208a7b4(u16 aid);

void func_0208a83c(void) {
    u16 aid;
    func_0208abb4(3);
    for (aid = 1; aid < 16; aid++) {
        s32 bit = 1 << aid;
        if ((data_0212037c->f2 & bit) && !(data_0212037c->f4 & bit)) {
            if (!(data_0212037c->f6 & bit)) {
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
                func_0208a7b4(aid);
            }
        }
    }
}

#pragma thumb reset
