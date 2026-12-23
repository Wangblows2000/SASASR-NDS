/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilTask_DeleteLater();
extern u8 sState_util_step_bar[];

void DWCUtilStepBar_EndSlideInTask(s32 p0) {
    DWCUtilTask_DeleteLater(0, p0);
    *(u32 *)((u8 *)*(u32 *)((u8 *)sState_util_step_bar + 0x4) + 0x14) = 0;
}

#pragma thumb reset
