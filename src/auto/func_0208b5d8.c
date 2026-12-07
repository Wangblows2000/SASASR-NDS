/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208ad44();
s32 func_020d86f4();

void func_0208b5d8(u8 *p0) {
    if (*(u16 *)((u8 *)p0 + 0x2) == 8) {
        func_0208ad44(9);
        func_020d86f4();
    }
}

#pragma thumb reset
