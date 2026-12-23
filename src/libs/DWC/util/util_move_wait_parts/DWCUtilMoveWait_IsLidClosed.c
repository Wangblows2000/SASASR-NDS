#include <nitro/types.h>
#include "libs/DWC/util/util_move_wait.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 DWCUtilMoveWait_IsLidClosed(void) {
    if (((s32)(0x8000 & *(u16 *)0x2ffffa8) >> 0xf) != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
