/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_button_bar[];
s32 DWCUtilTask_SetFunction();
void DWCUtilButtonBar_TaskSlideOut();

void DWCUtilButtonBar_Close(void) {
    *(u8 *)((u8 *)*(u32 *)sWork_util_button_bar + 0x19) = 1;
    DWCUtilTask_SetFunction(*(u32 *)((u8 *)*(u32 *)sWork_util_button_bar + 0xc), (u32)DWCUtilButtonBar_TaskSlideOut, 1);
}

#pragma thumb reset
