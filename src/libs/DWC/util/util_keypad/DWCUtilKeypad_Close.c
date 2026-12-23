/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_keypad[];
s32 DWCUtilObj_Destroy();
void DWCUtilKeypad_SlideOutButtons();
s32 DWCUtilTask_SetFunction();

void DWCUtilKeypad_Close(void) {
    DWCUtilObj_Destroy(*(u32 *)((u8 *)*(u32 *)sWork_util_keypad + 0x58));
    DWCUtilTask_SetFunction(*(u32 *)((u8 *)*(u32 *)sWork_util_keypad + 0x5c), (u32)DWCUtilKeypad_SlideOutButtons);
}

#pragma thumb reset
