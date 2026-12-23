/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_message_box[];
s32 DWCUtilTask_DeleteLater();
void DWCUtilMessageBox_CloseDelayTask();
s32 DWCUtilTask_Add();

void DWCUtilMessageBox_Close(void) {
    DWCUtilTask_DeleteLater(0, *(u32 *)((u8 *)*(u32 *)sWork_util_message_box + 0x14));
    s32 t0 = DWCUtilTask_Add(1, (u32)DWCUtilMessageBox_CloseDelayTask, 0, 0x78);
    *(u32 *)((u8 *)*(u32 *)sWork_util_message_box + 0x14) = t0;
}

#pragma thumb reset
