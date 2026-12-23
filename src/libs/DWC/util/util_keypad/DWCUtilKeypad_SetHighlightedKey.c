/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_keypad[];
s32 DWCUtilKeypad_SetKeyHighlight();

void DWCUtilKeypad_SetHighlightedKey(s32 p0) {
    if ((s32)p0 != *(s8 *)((u8 *)*(u32 *)sWork_util_keypad + 0x62)) {
        DWCUtilKeypad_SetKeyHighlight(p0, 1);
        DWCUtilKeypad_SetKeyHighlight(*(s8 *)((u8 *)*(u32 *)sWork_util_keypad + 0x62), 0);
        *(u8 *)(*(u32 *)sWork_util_keypad + 0x62) = p0;
    }
}

#pragma thumb reset
