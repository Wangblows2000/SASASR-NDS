/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_keypad[];

s32 DWCUtilKeypad_GetPressedCode(void) {
    return *(u8 *)(*(u32 *)sWork_util_keypad + 0x60);
}

#pragma thumb reset
