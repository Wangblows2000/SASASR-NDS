/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilButtonBar_GetPressed();
void DWCUtilAoss_VBlankTask();
s32 DWCUtilTask_Add();
extern u8 sWork_util_aoss[];
void DWCUtilAoss_Main();
s32 DWCUtil_SetState();

void DWCUtilAoss_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        s32 t1 = DWCUtilTask_Add(1, (u32)DWCUtilAoss_VBlankTask, 0, 0x78);
        *(u32 *)((u8 *)sWork_util_aoss + 0x4) = t1;
        DWCUtil_SetState((u32)DWCUtilAoss_Main, sWork_util_aoss);
    }
}

#pragma thumb reset
