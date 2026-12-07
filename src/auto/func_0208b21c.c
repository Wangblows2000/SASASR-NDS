/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208ad94();
s32 func_0208b7dc();
s32 func_0208b240();
s32 func_0208ad44();

void func_0208b21c(u8 *p0) {
    s32 t0 = *(u16 *)((u8 *)p0 + 0x2);
    if (t0 != 0) {
        func_0208ad94(t0);
        func_0208b7dc();
        return;
    }
    s32 t1 = func_0208b240();
    if (t1 == 0) {
        func_0208ad44(9);
    }
}

#pragma thumb reset
