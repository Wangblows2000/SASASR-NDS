/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sUiVramQueue[];

s32 UiVramQueue_IsEmpty(void) {
    if (*(u32 *)((u8 *)sUiVramQueue + 0xc) == 0) {
        if (*(u32 *)sUiVramQueue == 0) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
