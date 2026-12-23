#include <nitro/types.h>
#include <w29/snd35c.h>
#include <w29/rect.h>

#pragma thumb on

extern u8 kKnobHeights_util_scroll_bar[];

void DWCUtilScrollBar_GetPartRect(s32 sel, UnkRect_w29 *r) {
    u16 x = sScrollBar_util_scroll_bar->f10;
    r->x0 = x;
    r->x1 = x + 12;
    switch (sel) {
    case 0:
        break;
    case 1:
        r->y0 = sScrollBar_util_scroll_bar->f12 + sScrollBar_util_scroll_bar->f1a;
        r->y1 = r->y0 + kKnobHeights_util_scroll_bar[sScrollBar_util_scroll_bar->f1b];
        break;
    case 2:
        r->y0 = sScrollBar_util_scroll_bar->f12 - 13;
        r->y1 = sScrollBar_util_scroll_bar->f12;
        break;
    case 3:
        r->y0 = sScrollBar_util_scroll_bar->f12 + sScrollBar_util_scroll_bar->f19;
        r->y1 = *(volatile u16 *)&r->y0 + 13;
        break;
    case 4: {
        u16 y = sScrollBar_util_scroll_bar->f12;
        r->y0 = y;
        r->y1 = y + sScrollBar_util_scroll_bar->f19;
        break;
    }
    }
}

#pragma thumb reset
