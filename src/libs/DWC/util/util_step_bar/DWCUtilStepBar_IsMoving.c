/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_util_step_bar[];

s32 DWCUtilStepBar_IsMoving(void) {
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)sState_util_step_bar + 0x4) + 0x14) != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
