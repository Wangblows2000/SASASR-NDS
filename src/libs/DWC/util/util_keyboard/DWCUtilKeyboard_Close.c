/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_keyboard[];
s32 DWCUtilObj_Destroy();
void DWCUtilKeyboard_SlideOutButtons();
s32 DWCUtilTask_SetFunction();

void DWCUtilKeyboard_Close(void) {
    DWCUtilObj_Destroy(*(u32 *)((u8 *)*(u32 *)sWork_util_keyboard + 0x114));
    DWCUtilTask_SetFunction(*(u32 *)((u8 *)*(u32 *)sWork_util_keyboard + 0x118), (u32)DWCUtilKeyboard_SlideOutButtons);
}

#pragma thumb reset
