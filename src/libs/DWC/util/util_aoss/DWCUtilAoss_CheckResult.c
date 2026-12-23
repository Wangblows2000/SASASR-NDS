/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilButtonBar_GetPressed();
extern u8 sWork_util_aoss[];
s32 DWCUtilTask_DeleteLater();
s32 DWCUtilButtonBar_DisableInput();
void DWCUtilAoss_Cancel();
s32 DWCUtil_SetState();

void DWCUtilAoss_CheckResult(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 == 0) {
        s32 t1 = *(u32 *)((u8 *)sWork_util_aoss + 0x4);
        if (t1 != 0) {
            DWCUtilTask_DeleteLater(1, t1);
            *(u32 *)((u8 *)sWork_util_aoss + 0x4) = 0;
            DWCUtilButtonBar_DisableInput(0);
            DWCUtil_SetState((u32)DWCUtilAoss_Cancel);
        }
    }
}

#pragma thumb reset
