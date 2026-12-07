/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208ad44();

void func_0208b2c8(u8 *p0) {
    if (*(u16 *)((u8 *)p0 + 0x2) != 0) {
        func_0208ad44(0xa);
        return;
    }
    func_0208ad44(0);
}

#pragma thumb reset
