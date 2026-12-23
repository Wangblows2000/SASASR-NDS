#include <nitro/types.h>
#include <w29/snd35c.h>
#include <w29/rect.h>

#pragma thumb on

extern u8 kKnobHeights_util_scroll_bar[];
void DWCUtilInput_GetTouchPoint(UnkTp_w29 *tp);
void DWCUtilScrollBar_PlaceKnob(s32 v);

void DWCUtilScrollBar_JumpToTouch(void) {
    UnkTp_w29 tp;
    UnkStruct_0212035c *s;
    u8 h;
    s32 v;
    DWCUtilInput_GetTouchPoint(&tp);
    s = sScrollBar_util_scroll_bar;
    h = kKnobHeights_util_scroll_bar[s->f1b];
    v = tp.y - s->f12 - ((u32)h >> 1);
    if (v < 0) {
        v = 0;
    } else if (v >= s->f19 - h) {
        v = s->f19 - h;
    }
    DWCUtilScrollBar_PlaceKnob(v);
    sScrollBar_util_scroll_bar->f1d = 3;
}

#pragma thumb reset
