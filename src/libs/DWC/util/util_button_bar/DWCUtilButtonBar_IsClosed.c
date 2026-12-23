/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_button_bar[];

s32 DWCUtilButtonBar_IsClosed(void) {
    s32 t0 = *(u32 *)sWork_util_button_bar;
    if (t0 == 0) {
        return 1;
    }
    if (*(u8 *)((u8 *)t0 + 0x19) == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
