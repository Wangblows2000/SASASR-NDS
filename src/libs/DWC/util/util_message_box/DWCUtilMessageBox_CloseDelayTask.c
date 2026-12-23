/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_message_box[];
void DWCUtilMessageBox_SlideOutTask();
s32 DWCUtilTask_SetFunction();

void DWCUtilMessageBox_CloseDelayTask(s32 p0) {
    s32 t0 = *(u32 *)sWork_util_message_box;
    s32 t1 = (*(u8 *)((u8 *)*(u32 *)sWork_util_message_box + 0x1d) + 0x1);
    *(u8 *)((u8 *)t0 + 0x1d) = t1;
    if ((u32)*(u8 *)((u8 *)*(u32 *)sWork_util_message_box + 0x1d) >= (u32)8) {
        DWCUtilTask_SetFunction(p0, (u32)DWCUtilMessageBox_SlideOutTask, t1, t0);
    }
}

#pragma thumb reset
