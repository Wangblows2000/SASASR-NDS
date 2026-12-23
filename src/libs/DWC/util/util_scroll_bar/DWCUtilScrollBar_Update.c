#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x14];
    u8 f14[4];
    u8 f18;
    u8 pad19;
    u8 f1a;
    u8 f1b;
    u8 f1c;
    u8 f1d;
    u8 f1e;
} UnkStruct_020882e4;

extern UnkStruct_020882e4 *sScrollBar_util_scroll_bar;

s32 DWCUtilScrollBar_GetTouchedPart(void);
void DWCUtilSound_PlaySe(s32 se);
void DWCUtilSound_SetVolume(s32 a);
void DWCUtilInput_GetTouchPoint(void *p);
void DWCUtilScrollBar_PressArrow(s32 a);
void DWCUtilScrollBar_JumpToTouch(void);
void DWCUtilScrollBar_UpdateDrag(void);
s32 DWCUtilScrollBar_GetHeldArrow(s32 a);

void DWCUtilScrollBar_Update(void) {
    sScrollBar_util_scroll_bar->f1d = 0;
    switch (sScrollBar_util_scroll_bar->f1c) {
    case 0:
        if (sScrollBar_util_scroll_bar->f1e != 0) {
            break;
        }
        switch (DWCUtilScrollBar_GetTouchedPart()) {
        case 0:
            break;
        case 1:
            if (sScrollBar_util_scroll_bar->f1b == 0) {
                break;
            }
            DWCUtilSound_PlaySe(0x16);
            DWCUtilSound_SetVolume(0);
            sScrollBar_util_scroll_bar->f1d = 1;
            DWCUtilInput_GetTouchPoint(sScrollBar_util_scroll_bar->f14);
            sScrollBar_util_scroll_bar->f18 = sScrollBar_util_scroll_bar->f1a;
            sScrollBar_util_scroll_bar->f1c = 1;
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
        if (DWCUtilScrollBar_GetHeldArrow(2) != 2) {
            sScrollBar_util_scroll_bar->f1d = 5;
            sScrollBar_util_scroll_bar->f1c = 0;
            break;
        }
        if (DWCUtilScrollBar_GetTouchedPart() == 2) {
            DWCUtilScrollBar_PressArrow(2);
        }
        break;
    case 3:
        if (DWCUtilScrollBar_GetHeldArrow(3) != 3) {
            sScrollBar_util_scroll_bar->f1d = 7;
            sScrollBar_util_scroll_bar->f1c = 0;
            break;
        }
        if (DWCUtilScrollBar_GetTouchedPart() == 3) {
            DWCUtilScrollBar_PressArrow(3);
        }
        break;
    }
}

#pragma thumb reset
