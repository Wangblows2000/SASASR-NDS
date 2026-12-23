/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_message_box[];
s32 G2x_ChangeBlendBrightness_();
void DWCUtilMessageBox_SlideInTask();
s32 DWCUtilTask_SetFunction();

void DWCUtilMessageBox_DimTask(s32 p0) {
    *(u8 *)((u8 *)*(u32 *)sWork_util_message_box + 0x1a) = (*(s8 *)((u8 *)*(u32 *)sWork_util_message_box + 0x1a) - 0x1);
    G2x_ChangeBlendBrightness_(0x4000050, *(s8 *)((u8 *)*(u32 *)sWork_util_message_box + 0x1a));
    if (*(s8 *)((u8 *)*(u32 *)sWork_util_message_box + 0x1a) <= -12) {
        DWCUtilTask_SetFunction(p0, (u32)DWCUtilMessageBox_SlideInTask);
    }
}

#pragma thumb reset
