/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_move_confirm[];

void DWCUtilMoveConfirm_OnMultibootEvent(void) {
    *(u8 *)sWork_util_move_confirm = 1;
}

#pragma thumb reset
