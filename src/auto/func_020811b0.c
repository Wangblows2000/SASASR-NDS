/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020811c0();
s32 func_020811e8();
s32 func_020811ec();

void func_020811b0(void) {
    func_020811c0();
    func_020811e8();
    func_020811ec();
}

#pragma thumb reset
