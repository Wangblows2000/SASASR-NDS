/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sScrollBar_util_scroll_bar[];
s32 DWCUtilObj_SetPosition();

void DWCUtilScrollBar_PlaceKnob(s32 p0) {
    DWCUtilObj_SetPosition(*(u32 *)*(u32 *)sScrollBar_util_scroll_bar, -1, *(u16 *)((u8 *)*(u32 *)sScrollBar_util_scroll_bar + 0x10), ((s32)p0 + *(u16 *)((u8 *)*(u32 *)sScrollBar_util_scroll_bar + 0x12)));
    *(u8 *)((u8 *)*(u32 *)sScrollBar_util_scroll_bar + 0x1a) = p0;
}

#pragma thumb reset
