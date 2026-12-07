/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206c85c();
s32 func_0206c950();
s32 func_0206c250();

void func_0206b4b4(u8 *p0) {
    func_0206c85c();
    if (*(u32 *)((u8 *)p0 + 0x8) != 0) {
        func_0206c950(p0);
    }
    func_0206c250(p0, 0);
}

#pragma thumb reset
