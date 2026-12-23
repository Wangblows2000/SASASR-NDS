/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_ResetSystem();

void Script_ResetSystem(void) {
    OS_ResetSystem(0);
}

#pragma thumb reset
