/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208ad94();
s32 func_0208ad44();
void func_0208b5d8();
s32 func_020de624();

void func_0208b620(u8 *p0) {
    s32 t0 = *(u16 *)((u8 *)p0 + 0x2);
    if (t0 != 0) {
        func_0208ad94(t0);
        func_0208ad44(0xa);
        return;
    }
    s32 t1 = func_020de624((u32)func_0208b5d8);
    if (t1 != 0) {
        func_0208ad94();
        func_0208ad44(0xa);
        return;
    }
    func_0208ad44(1);
}

#pragma thumb reset
