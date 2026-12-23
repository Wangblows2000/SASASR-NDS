/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_keyboard[];
s32 DWCUtilKeyboard_SetKeyHighlight();

void DWCUtilKeyboard_SetHighlightedKey(s32 p0) {
    if ((s32)p0 != *(s8 *)((u8 *)*(u32 *)sWork_util_keyboard + 0x11f)) {
        DWCUtilKeyboard_SetKeyHighlight(p0, 1);
        DWCUtilKeyboard_SetKeyHighlight(*(s8 *)((u8 *)*(u32 *)sWork_util_keyboard + 0x11f), 0);
        *(u8 *)((u8 *)*(u32 *)sWork_util_keyboard + 0x11f) = p0;
    }
}

#pragma thumb reset
