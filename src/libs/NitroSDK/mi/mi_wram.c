#include <nitro/types.h>
#include "libs/NitroSDK/mi/mi_wram.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void MI_SetWramBank(s32 p0) {
    *(volatile u8 *)DSREG(0x4000247) = p0;
}

#pragma thumb reset
