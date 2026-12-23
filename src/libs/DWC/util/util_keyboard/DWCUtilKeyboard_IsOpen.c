/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_keyboard[];

s32 DWCUtilKeyboard_IsOpen(void) {
    if (*(u32 *)sWork_util_keyboard != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
