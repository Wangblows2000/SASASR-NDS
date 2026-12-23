/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MBi_CallReset();

void MBi_OnReset(void) {
    MBi_CallReset();
}

#pragma thumb reset
