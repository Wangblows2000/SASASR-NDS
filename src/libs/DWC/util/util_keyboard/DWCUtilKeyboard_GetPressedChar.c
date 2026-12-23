/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_keyboard[];

s32 DWCUtilKeyboard_GetPressedChar(void) {
    return *(u8 *)((u8 *)*(u32 *)sWork_util_keyboard + 0x11c);
}

#pragma thumb reset
