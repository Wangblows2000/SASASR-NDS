/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208ad44();
s32 func_0208ad94();

void func_0208b2a8(u8 *p0) {
    if (*(u16 *)((u8 *)p0 + 0x2) != 0) {
        func_0208ad44(9);
        func_0208ad94(*(u16 *)((u8 *)p0 + 0x2));
        return;
    }
    func_0208ad44(1);
}

#pragma thumb reset
