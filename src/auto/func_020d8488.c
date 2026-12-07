/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WaitByLoop();
s32 func_020d620c();

void func_020d8488(void) {
    WaitByLoop(1);
    func_020d620c(1, 1);
}

#pragma thumb reset
