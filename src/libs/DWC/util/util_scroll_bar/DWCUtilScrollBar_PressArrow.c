/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sScrollBar_util_scroll_bar[];

void DWCUtilScrollBar_PressArrow(s32 p0) {
    *(u8 *)((u8 *)*(u32 *)sScrollBar_util_scroll_bar + 0x1c) = p0;
    s32 v0 = 4;
    if ((s32)p0 != 2) {
        v0 = 6;
    }
    *(u8 *)((u8 *)*(u32 *)sScrollBar_util_scroll_bar + 0x1d) = v0;
}

#pragma thumb reset
