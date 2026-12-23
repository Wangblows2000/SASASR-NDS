/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_button_bar[];

void DWCUtilButtonBar_DisableInput(void) {
    *(u8 *)((u8 *)*(u32 *)sWork_util_button_bar + 0x18) = 1;
}

#pragma thumb reset
