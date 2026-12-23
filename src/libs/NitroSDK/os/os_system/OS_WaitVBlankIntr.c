/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WaitByLoop();
s32 OS_WaitIrq();

void OS_WaitVBlankIntr(void) {
    WaitByLoop(1);
    OS_WaitIrq(1, 1);
}

#pragma thumb reset
