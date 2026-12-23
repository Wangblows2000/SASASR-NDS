/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_keyboard[];

void DWCUtilKeyboard_SetEraseEnabled(s32 p0) {
    *(u8 *)((u8 *)*(u32 *)sWork_util_keyboard + 0x123) = p0;
}

#pragma thumb reset
