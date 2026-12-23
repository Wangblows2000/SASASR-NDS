/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_keypad[];

void DWCUtilKeypad_SetTypeEnabled(s32 p0) {
    *(u8 *)(*(u32 *)sWork_util_keypad + 0x67) = p0;
}

#pragma thumb reset
