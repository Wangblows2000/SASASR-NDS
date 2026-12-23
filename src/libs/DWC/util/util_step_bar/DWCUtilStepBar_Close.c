/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_util_step_bar[];
void DWCUtilStepBar_SlideOutStep3Task();
s32 DWCUtilTask_Add();

void DWCUtilStepBar_Close(void) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)sState_util_step_bar + 0x4) + 0x18) = 1;
    s32 t0 = DWCUtilTask_Add(0, (u32)DWCUtilStepBar_SlideOutStep3Task, 0, 0x78);
    *(u32 *)((u8 *)*(u32 *)((u8 *)sState_util_step_bar + 0x4) + 0x14) = t0;
}

#pragma thumb reset
