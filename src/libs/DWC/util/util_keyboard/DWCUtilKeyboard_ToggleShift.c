/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_keyboard[];
s32 DWCUtilKeyboard_SetPage();
s32 DWCUtilSound_PlaySe();

void DWCUtilKeyboard_ToggleShift(void) {
    s32 t0 = *(u32 *)sWork_util_keyboard;
    s32 v1 = *(u8 *)((u8 *)*(u32 *)sWork_util_keyboard + 0x11d);
    if (*(u8 *)((u8 *)*(u32 *)sWork_util_keyboard + 0x11d) != 1) {
        v1 = 1;
    } else {
        v1 = 0;
    }
    DWCUtilKeyboard_SetPage(v1, t0);
    DWCUtilSound_PlaySe(1);
}

#pragma thumb reset
