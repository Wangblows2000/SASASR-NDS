#include <nitro/types.h>
#include "libs/DWC/util/util_scroll_bar.h"
#include "libs/DWC/util/util_ap_list.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_obj.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/NitroSDK/fx/fx_cp.h"

#pragma thumb on

s32 DWCUtilScrollBar_GetPosition(void) {
    return *(u8 *)((u8 *)*(u32 *)((u8 *)&sScrollBar_util_scroll_bar) + 0x1a);
}

s32 DWCUtilScrollBar_GetEvent(void) {
    return *(u8 *)((u8 *)*(u32 *)((u8 *)&sScrollBar_util_scroll_bar) + 0x1d);
}

void DWCUtilScrollBar_SetPosition(void) {
    ((s32 (*)())DWCUtilScrollBar_PlaceKnob)();
}

void DWCUtilScrollBar_Enable(void) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)&sScrollBar_util_scroll_bar) + 0x1e) = 0;
}

void DWCUtilScrollBar_Disable(void) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)&sScrollBar_util_scroll_bar) + 0x1e) = 1;
}

void DWCUtilScrollBar_Update(void) {
    sScrollBar_util_scroll_bar->event = 0;
    switch (sScrollBar_util_scroll_bar->state) {
    case 0:
        if (sScrollBar_util_scroll_bar->isDisabled != 0) {
            break;
        }
        switch (DWCUtilScrollBar_GetTouchedPart()) {
        case 0:
            break;
        case 1:
            if (sScrollBar_util_scroll_bar->kind == 0) {
                break;
            }
            DWCUtilSound_PlaySe(0x16);
            DWCUtilSound_SetVolume(0);
            sScrollBar_util_scroll_bar->event = 1;
            DWCUtilInput_GetTouchPoint(((u8 *)&sScrollBar_util_scroll_bar->grabPos));
            sScrollBar_util_scroll_bar->grabPosition = sScrollBar_util_scroll_bar->position;
            sScrollBar_util_scroll_bar->state = 1;
            break;
        case 2:
            DWCUtilScrollBar_PressArrow(2);
            break;
        case 3:
            DWCUtilScrollBar_PressArrow(3);
            break;
        case 4:
            DWCUtilScrollBar_JumpToTouch();
            break;
        }
        break;
    case 1:
        DWCUtilScrollBar_UpdateDrag();
        break;
    case 2:
        if (((s32 (*)(s32))DWCUtilScrollBar_GetHeldArrow)(2) != 2) {
            sScrollBar_util_scroll_bar->event = 5;
            sScrollBar_util_scroll_bar->state = 0;
            break;
        }
        if (DWCUtilScrollBar_GetTouchedPart() == 2) {
            DWCUtilScrollBar_PressArrow(2);
        }
        break;
    case 3:
        if (((s32 (*)(s32))DWCUtilScrollBar_GetHeldArrow)(3) != 3) {
            sScrollBar_util_scroll_bar->event = 7;
            sScrollBar_util_scroll_bar->state = 0;
            break;
        }
        if (DWCUtilScrollBar_GetTouchedPart() == 3) {
            DWCUtilScrollBar_PressArrow(3);
        }
        break;
    }
}

void DWCUtilScrollBar_UpdateDrag(void) {
    TouchPos tp;
    s32 v;
    DWCUtilScrollBar *s;
    if (DWCUtilInput_IsTouchHeld(kDWCUtilScreenRect)) {
        DWCUtilInput_GetTouchPoint((u8 *)&tp);
        s = sScrollBar_util_scroll_bar;
        if (tp.x >= s->x - 30) {
            v = s->grabPosition + (tp.y - s->grabPos.y);
            if (v < 0) {
                v = 0;
            } else {
                s32 m = s->length - kKnobHeights_util_scroll_bar[s->kind];
                if (v >= m) {
                    v = m;
                }
            }
            DWCUtilScrollBar_UpdateDragSound(v);
            DWCUtilScrollBar_PlaceKnob(v);
            sScrollBar_util_scroll_bar->event = 2;
            return;
        }
    }
    DWCUtilSound_StopSe();
    sScrollBar_util_scroll_bar->state = 0;
    sScrollBar_util_scroll_bar->event = 3;
}

void DWCUtilScrollBar_UpdateDragSound(s32 v) {
    s32 d = sScrollBar_util_scroll_bar->position - v;
    s32 vol;
    s32 pan;
    if (d < 0) {
        d = -d;
    }
    if (d < 2) {
        vol = 0;
    } else if (d < 6) {
        vol = FX_DivS32(0x7f, 6 - d);
    } else {
        vol = 0x7f;
    }
    DWCUtilSound_SetVolume(vol);
    if (d < 2) {
        pan = -0x100;
    } else if (d < 6) {
        pan = FX_DivS32(0x200, 6 - d) - 0x100;
    } else {
        pan = 0x100;
    }
    DWCUtilSound_SetPitch(0xffff, pan);
}

void DWCUtilScrollBar_PressArrow(s32 p0) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)&sScrollBar_util_scroll_bar) + 0x1c) = p0;
    s32 v0 = 4;
    if ((s32)p0 != 2) {
        v0 = 6;
    }
    *(u8 *)((u8 *)*(u32 *)((u8 *)&sScrollBar_util_scroll_bar) + 0x1d) = v0;
}

void DWCUtilScrollBar_JumpToTouch(void) {
    TouchPos tp;
    DWCUtilScrollBar *s;
    u8 h;
    s32 v;
    DWCUtilInput_GetTouchPoint((u8 *)&tp);
    s = sScrollBar_util_scroll_bar;
    h = kKnobHeights_util_scroll_bar[s->kind];
    v = tp.y - s->y - ((u32)h >> 1);
    if (v < 0) {
        v = 0;
    } else if (v >= s->length - h) {
        v = s->length - h;
    }
    DWCUtilScrollBar_PlaceKnob(v);
    sScrollBar_util_scroll_bar->event = 3;
}

s32 DWCUtilScrollBar_GetTouchedPart(void) {
    Rect16 r;
    s32 i;
    i = 1;
    DWCUtilScrollBar_GetPartRect(1, &r);
    if (DWCUtilInput_IsTouchRepeated((u8 *)&r)) {
        return i;
    }
    for (i = 2; i <= 3; i++) {
        DWCUtilScrollBar_GetPartRect(i, &r);
        if (DWCUtilInput_IsTouchRepeated((u8 *)&r)) {
            return i;
        }
    }
    i = 4;
    DWCUtilScrollBar_GetPartRect(4, &r);
    if (!DWCUtilInput_IsTouchPressed((u8 *)&r)) {
        i = 0;
    }
    return i;
}

s32 DWCUtilScrollBar_GetHeldArrow(void) {
    Rect16 r;
    s32 i;
    for (i = 2; i <= 3; i++) {
        DWCUtilScrollBar_GetPartRect(i, &r);
        if (DWCUtilInput_IsTouchHeld((u8 *)&r)) {
            return i;
        }
    }
    return 0;
}

void DWCUtilScrollBar_GetPartRect(s32 sel, Rect16 *r) {
    u16 x = sScrollBar_util_scroll_bar->x;
    r->left = x;
    r->right = x + 12;
    switch (sel) {
    case 0:
        break;
    case 1:
        r->top = sScrollBar_util_scroll_bar->y + sScrollBar_util_scroll_bar->position;
        r->bottom = r->top + kKnobHeights_util_scroll_bar[sScrollBar_util_scroll_bar->kind];
        break;
    case 2:
        r->top = sScrollBar_util_scroll_bar->y - 13;
        r->bottom = sScrollBar_util_scroll_bar->y;
        break;
    case 3:
        r->top = sScrollBar_util_scroll_bar->y + sScrollBar_util_scroll_bar->length;
        r->bottom = *(volatile u16 *)&r->top + 13;
        break;
    case 4: {
        u16 y = sScrollBar_util_scroll_bar->y;
        r->top = y;
        r->bottom = y + sScrollBar_util_scroll_bar->length;
        break;
    }
    }
}

void DWCUtilScrollBar_PlaceKnob(s32 p0) {
    DWCUtilObj_SetPosition((DWCUtilObj *)(*(u32 *)*(u32 *)((u8 *)&sScrollBar_util_scroll_bar)), -1, *(u16 *)((u8 *)*(u32 *)((u8 *)&sScrollBar_util_scroll_bar) + 0x10), ((s32)p0 + *(u16 *)((u8 *)*(u32 *)((u8 *)&sScrollBar_util_scroll_bar) + 0x12)));
    *(u8 *)((u8 *)*(u32 *)((u8 *)&sScrollBar_util_scroll_bar) + 0x1a) = p0;
}

#pragma thumb reset

