#include <nitro/types.h>
#include <w29/snd35c.h>

#pragma thumb on

typedef struct {
    u16 x;
    u16 y;
} UnkTp;

extern u8 kDWCUtilScreenRect[];
extern u8 kKnobHeights_util_scroll_bar[];
BOOL DWCUtilInput_IsTouchHeld(void *p);
void DWCUtilInput_GetTouchPoint(UnkTp *tp);
void DWCUtilScrollBar_UpdateDragSound(s32 v);
void DWCUtilScrollBar_PlaceKnob(s32 v);
void DWCUtilSound_StopSe(void);

void DWCUtilScrollBar_UpdateDrag(void) {
    UnkTp tp;
    s32 v;
    UnkStruct_0212035c *s;
    if (DWCUtilInput_IsTouchHeld(kDWCUtilScreenRect)) {
        DWCUtilInput_GetTouchPoint(&tp);
        s = sScrollBar_util_scroll_bar;
        if (tp.x >= s->f10 - 30) {
            v = s->f18 + (tp.y - s->f16);
            if (v < 0) {
                v = 0;
            } else {
                s32 m = s->f19 - kKnobHeights_util_scroll_bar[s->f1b];
                if (v >= m) {
                    v = m;
                }
            }
            DWCUtilScrollBar_UpdateDragSound(v);
            DWCUtilScrollBar_PlaceKnob(v);
            sScrollBar_util_scroll_bar->f1d = 2;
            return;
        }
    }
    DWCUtilSound_StopSe();
    sScrollBar_util_scroll_bar->f1c = 0;
    sScrollBar_util_scroll_bar->f1d = 3;
}

#pragma thumb reset
