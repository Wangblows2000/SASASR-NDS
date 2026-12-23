/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sScrollBar_util_scroll_bar[];

s32 DWCUtilScrollBar_GetEvent(void) {
    return *(u8 *)((u8 *)*(u32 *)sScrollBar_util_scroll_bar + 0x1d);
}

#pragma thumb reset
