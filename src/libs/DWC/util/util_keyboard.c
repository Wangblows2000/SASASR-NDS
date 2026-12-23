#include <nitro/types.h>
#include "libs/DWC/util/util_keyboard.h"
#include "libs/DWC/util/util_ap_list.h"
#include "libs/DWC/util/util_cell.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_keypad.h"
#include "libs/DWC/util/util_obj.h"
#include "libs/DWC/util/util_rect.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_task.h"
#include "libs/DWC/util/util_text.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSystem/g2d/types.h"

typedef struct UnkStruct_0212027c_DWCUtilKeyboard_SetKeyHighlight UnkStruct_0212027c_DWCUtilKeyboard_SetKeyHighlight;

struct UnkStruct_0212027c_DWCUtilKeyboard_SetKeyHighlight {
    u8 pad0[0x30];
    GXOamAttr *a[0x2f];   /* 0x30 */
    GXOamAttr *b[4];      /* 0xec */
    void *c[1];         /* 0xfc */
};

#pragma thumb on
void DWCUtilKeyboard_Open(void)
{
    u16 rect[4] = {0};
    u32 tmp;
    u16 text[2];
    int i;
    int j;
    int idx;
    void *w;
    int k;

    rect[2] = 0x11;
    rect[3] = 0x12;
    (*(DWCUtilKeyboard * *)&sWork_util_keyboard) = ((void * (*)(u32, u32))DWCUtilHeap_Alloc)(sizeof(DWCUtilKeyboard), 4);
    (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->pressedChar = 0xff;
    (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 0;
    (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->isEraseEnabled = 1;
    (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->isTypeEnabled = 1;
    for (i = 0; i < 0x2f; i++) {
        (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->keys[i] = (GXOamAttr *)DWCUtilCell_CreateOam(0, 0x34);
        (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->keys[i]->attr01 = ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->keys[i]->attr01 & 0xc1fffcff) | 0x200;
        (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->keys[i]->attr2 = ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->keys[i]->attr2 & ~0xc00) | 0xc00;
    }
    for (i = 0; i < 4; i++) {
        (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->modKeys[i] = (GXOamAttr *)DWCUtilCell_CreateOam(0, kModKeyCells_util_keyboard[i]);
        (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->modKeys[i]->attr01 = ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->modKeys[i]->attr01 & 0xc1fffcff) | 0x200;
        (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->modKeys[i]->attr2 = ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->modKeys[i]->attr2 & ~0xc00) | 0xc00;
    }
    for (i = 0; i < 2; i++) {
        (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->buttons[i] = DWCUtilCell_CreateObj(0, kButtonCells_util_keyboard[i], 1);
        DWCUtilObj_SetEffect((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->buttons[i], -1, 0x200, 0);
        DWCUtilObj_SetPriority((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->buttons[i], -1, 3);
    }
    text[1] = 0;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            w = DWCUtilText_CreateObjCanvas(0, 0x1c, 2, 0, &tmp, 0);
            k = 0;
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->labelCanvases[i][j] = w;
            idx = j * 12;
            rect[0] = 0;
            for (; k < 12; k++, idx++) {
                text[0] = kPageLabels_util_keyboard[i][idx];
                DWCUtilText_DrawTextRect((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->labelCanvases[i][j], rect[0], rect[1], rect[2], rect[3], 2, 0x480, (s32)text);
                rect[0] += 0x12;
            }
            if (i == 0) {
                (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->labelObjs[j] = ((void * (*)(int, u32, int))DWCUtilObj_Create)(0, tmp, 1);
            }
        }
    }
    (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursor = DWCUtilCell_CreateObj(0, 0x40, 1);
    DWCUtilObj_SetEffect((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursor, -1, 0x200, 0);
    DWCUtilObj_SetPriority((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursor, -1, 2);
    (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->task = ((void * (*)(int, void (*)(void *), int, int))DWCUtilTask_Add)(0, DWCUtilKeyboard_SlideInRow0, 0, 0x78);
    DWCUtilKeyboard_SetRowPosition((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->page, 0, 0xc0);
}

void DWCUtilKeyboard_Close(void) {
    DWCUtilObj_Destroy((DWCUtilObj *)*(u32 *)((u8 *)*(u32 *)((u8 *)&sWork_util_keyboard) + 0x114));
    DWCUtilTask_SetFunction((u8 *)*(u32 *)((u8 *)*(u32 *)((u8 *)&sWork_util_keyboard) + 0x118), (u32)DWCUtilKeyboard_SlideOutButtons);
}

s32 DWCUtilKeyboard_GetPressedChar(void) {
    return *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_keyboard) + 0x11c);
}

void DWCUtilKeyboard_SetEraseEnabled(s32 p0) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_keyboard) + 0x123) = p0;
}

void DWCUtilKeyboard_SetTypeEnabled(s32 p0) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_keyboard) + 0x124) = p0;
}

s32 DWCUtilKeyboard_IsOpen(void) {
    if (*(u32 *)((u8 *)&sWork_util_keyboard) != 0) {
        return 1;
    }
    return 0;
}

/* OBJ position from OAM attr0/1 (inlined SDK-style getter). The caller passes
   (u32 *)&int_local: the cast pins a 4-byte frame slot per local in dsi/1.1
   even though both locals end up in registers -> dead `sub sp,#8`. */
static inline void GetObjPos_r1(const OamAttr_r1 *oam, u32 *x, u32 *y) {
    *x = (oam->attr01 & 0x01ff0000) >> 16;
    *y = oam->attr01 & 0xff;
}

void DWCUtilKeyboard_SlideInRow0(void *task) {
    int x;
    int y;
    GetObjPos_r1(*(OamAttr_r1 **)((*(u8 * *)&sWork_util_keyboard) + 0x30), (u32 *)&x, (u32 *)&y);
    y -= 0xc;
    if (y > 0x51) {
        DWCUtilKeyboard_SetRowPosition((*(u8 * *)&sWork_util_keyboard)[0x11d], 0, y);
        return;
    }
    DWCUtilKeyboard_SetRowPosition((*(u8 * *)&sWork_util_keyboard)[0x11d], 0, 0x51);
    DWCUtilKeyboard_SetRowPosition((*(u8 * *)&sWork_util_keyboard)[0x11d], 1, 0xc0);
    DWCUtilTask_SetFunction(task, (s32)DWCUtilKeyboard_SlideInRow1);
}

/* OBJ position from OAM attr0/1 (inlined SDK-style getter). The caller passes
   (u32 *)&int_local: the cast pins a 4-byte frame slot per local in dsi/1.1
   even though both locals end up in registers -> dead `sub sp,#8`. */

void DWCUtilKeyboard_SlideInRow1(void *task) {
    int x;
    int y;
    GetObjPos_r1(*(OamAttr_r1 **)((*(u8 * *)&sWork_util_keyboard) + 0x60), (u32 *)&x, (u32 *)&y);
    y -= 0xc;
    if (y > 0x67) {
        DWCUtilKeyboard_SetRowPosition((*(u8 * *)&sWork_util_keyboard)[0x11d], 1, y);
        return;
    }
    DWCUtilKeyboard_SetRowPosition((*(u8 * *)&sWork_util_keyboard)[0x11d], 1, 0x67);
    DWCUtilKeyboard_SetRowPosition((*(u8 * *)&sWork_util_keyboard)[0x11d], 2, 0xc0);
    DWCUtilTask_SetFunction(task, (s32)DWCUtilKeyboard_SlideInRow2);
}

/* OBJ position from OAM attr0/1 (inlined SDK-style getter). The caller passes
   (u32 *)&int_local: the cast pins a 4-byte frame slot per local in dsi/1.1
   even though both locals end up in registers -> dead `sub sp,#8`. */

void DWCUtilKeyboard_SlideInRow2(void *task) {
    int x;
    int y;
    GetObjPos_r1(*(OamAttr_r1 **)((*(u8 * *)&sWork_util_keyboard) + 0x90), (u32 *)&x, (u32 *)&y);
    y -= 0xc;
    if (y > 0x7d) {
        DWCUtilKeyboard_SetRowPosition((*(u8 * *)&sWork_util_keyboard)[0x11d], 2, y);
        return;
    }
    DWCUtilKeyboard_SetRowPosition((*(u8 * *)&sWork_util_keyboard)[0x11d], 2, 0x7d);
    DWCUtilKeyboard_SetRowPosition((*(u8 * *)&sWork_util_keyboard)[0x11d], 3, 0xc0);
    DWCUtilTask_SetFunction(task, (s32)DWCUtilKeyboard_SlideInRow3);
}

/* OBJ position from OAM attr0/1 (inlined SDK-style getter). The caller passes
   (u32 *)&int_local: the cast pins a 4-byte frame slot per local in dsi/1.1
   even though both locals end up in registers -> dead `sub sp,#8`. */

void DWCUtilKeyboard_SlideInRow3(void *task) {
    int x;
    int y;
    GetObjPos_r1(*(OamAttr_r1 **)((*(u8 * *)&sWork_util_keyboard) + 0xc0), (u32 *)&x, (u32 *)&y);
    y -= 0xc;
    if (y > 0x93) {
        DWCUtilKeyboard_SetRowPosition((*(u8 * *)&sWork_util_keyboard)[0x11d], 3, y);
        return;
    }
    DWCUtilKeyboard_SetRowPosition((*(u8 * *)&sWork_util_keyboard)[0x11d], 3, 0x93);
    DWCUtilKeyboard_SetRowPosition((*(u8 * *)&sWork_util_keyboard)[0x11d], 4, 0xc0);
    DWCUtilTask_SetFunction(task, (s32)DWCUtilKeyboard_SlideInButtons);
}

void DWCUtilKeyboard_SlideInButtons(void *task) {
    int x;
    int y;
    DWCUtilObj_GetPosition(*(void **)((*(u8 * *)&sWork_util_keyboard) + 0xfc), 0, (u8 *)&x, (u8 *)&y);
    y -= 0xc;
    if (y > 0xaa) {
        DWCUtilKeyboard_SetRowPosition((*(u8 * *)&sWork_util_keyboard)[0x11d], 4, y);
        return;
    }
    DWCUtilKeyboard_SetRowPosition((*(u8 * *)&sWork_util_keyboard)[0x11d], 4, 0xaa);
    DWCUtilKeyboard_UpdateCursor();
    DWCUtilTask_SetFunction(task, (s32)((void (*)(void *))DWCUtilKeyboard_Update));
}

void DWCUtilKeyboard_Update(void) {
    DWCUtilKeyboard_UpdateTouchStart();
    DWCUtilKeyboard_UpdateTouchEnd();
    DWCUtilKeyboard_UpdateTouchHold();
    DWCUtilKeyboard_UpdateButtons();
}

void DWCUtilKeyboard_UpdateTouchStart(void) {
    s16 rect[4];
    s32 i;

    if (!DWCUtilInput_IsTouchPressed(kDWCUtilScreenRect)) {
        return;
    }
    (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->touchedKey = -1;
    for (i = 0; i < 0x2f; i++) {
        DWCUtilRect_SetPosSize((u8 *)&kKeyPositions_util_keyboard[i], kKeySize_util_keyboard, (u8 *)rect);
        if (DWCUtilInput_IsTouchPressed((u8 *)rect)) {
            if ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->isTypeEnabled == 0) {
                DWCUtilSound_PlaySe(9);
                return;
            }
            DWCUtilSound_PlaySe(0);
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->touchedKey = i;
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        DWCUtilRect_SetPosSize((u8 *)&kModKeyPositions_util_keyboard[i], (u8 *)&kModKeySizes_util_keyboard[i], (u8 *)rect);
        if (DWCUtilInput_IsTouchPressed((u8 *)rect)) {
            if ((i == 3 && (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->isEraseEnabled == 0) || (i == 2 && (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->isTypeEnabled == 0)) {
                DWCUtilSound_PlaySe(9);
                return;
            }
            DWCUtilSound_PlaySe(kModKeySounds_util_keyboard[i]);
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->touchedKey = i + 0x2f;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCUtilRect_SetPosSize((u8 *)&kButtonPositions_util_keyboard[i], kButtonSize_util_keyboard, (u8 *)rect);
        if (DWCUtilInput_IsTouchPressed((u8 *)rect)) {
            DWCUtilSound_PlaySe(0);
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->touchedKey = i + 0x33;
            return;
        }
    }
}

void DWCUtilKeyboard_UpdateTouchEnd(void)
{
    s16 rect[4];
    s32 i;

    (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->pressedChar = 0;
    if (!DWCUtilInput_IsTouchReleased(kDWCUtilScreenRect)) {
        return;
    }
    for (i = 0; i < 0x2f; i++) {
        DWCUtilRect_SetPosSize((u8 *)&kKeyPositions_util_keyboard[i], kKeySize_util_keyboard, (u8 *)rect);
        if (DWCUtilInput_IsTouchReleased((u8 *)rect)) {
            if ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->touchedKey != i) {
                return;
            }
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->pressedChar = kPageCodes_util_keyboard[(*(DWCUtilKeyboard * *)&sWork_util_keyboard)->page][i];
            if ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->page == 1) {
                DWCUtilKeyboard_SetPage(0);
            }
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = i;
            DWCUtilKeyboard_UpdateCursor();
            return;
        }
    }
    for (i = 2; i < 4; i++) {
        DWCUtilRect_SetPosSize((u8 *)&kModKeyPositions_util_keyboard[i], (u8 *)&kModKeySizes_util_keyboard[i], (u8 *)rect);
        if (DWCUtilInput_IsTouchReleased((u8 *)rect)) {
            if ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->touchedKey != i + 0x2f) {
                return;
            }
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->pressedChar = kModKeyCodes_util_keyboard[i];
            if ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->page == 1) {
                DWCUtilKeyboard_SetPage(0);
            }
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = i + 0x2f;
            DWCUtilKeyboard_UpdateCursor();
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCUtilRect_SetPosSize((u8 *)&kButtonPositions_util_keyboard[i], kButtonSize_util_keyboard, (u8 *)rect);
        if (DWCUtilInput_IsTouchReleased((u8 *)rect)) {
            if ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->touchedKey != i + 0x33) {
                return;
            }
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->pressedChar = kButtonCodes_util_keyboard[i];
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = i + 0x33;
            DWCUtilKeyboard_UpdateCursor();
            return;
        }
    }
    DWCUtilRect_SetPosSize((u8 *)&kModKeyPositions_util_keyboard[0], (u8 *)&kModKeySizes_util_keyboard[0], (u8 *)rect);
    if (DWCUtilInput_IsTouchReleased((u8 *)rect)) {
        if ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->touchedKey != 0x2f) {
            return;
        }
        DWCUtilKeyboard_ToggleCapsLock();
        (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 0x2f;
        DWCUtilKeyboard_UpdateCursor();
        return;
    }
    DWCUtilRect_SetPosSize((u8 *)&kModKeyPositions_util_keyboard[1], (u8 *)&kModKeySizes_util_keyboard[1], (u8 *)rect);
    if (DWCUtilInput_IsTouchReleased((u8 *)rect)) {
        if ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->touchedKey != 0x30) {
            return;
        }
        DWCUtilKeyboard_ToggleShift();
        (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 0x30;
        DWCUtilKeyboard_UpdateCursor();
    }
}

void DWCUtilKeyboard_ToggleCapsLock(void) {
    s32 t0 = *(u32 *)((u8 *)&sWork_util_keyboard);
    s32 v1 = *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_keyboard) + 0x11d);
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_keyboard) + 0x11d) == 2) {
        v1 = 0;
    } else {
        v1 = 2;
    }
    ((s32 (*)())DWCUtilKeyboard_SetPage)(v1, t0);
    DWCUtilSound_PlaySe(1);
}

void DWCUtilKeyboard_ToggleShift(void) {
    s32 t0 = *(u32 *)((u8 *)&sWork_util_keyboard);
    s32 v1 = *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_keyboard) + 0x11d);
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_keyboard) + 0x11d) != 1) {
        v1 = 1;
    } else {
        v1 = 0;
    }
    ((s32 (*)())DWCUtilKeyboard_SetPage)(v1, t0);
    DWCUtilSound_PlaySe(1);
}

void DWCUtilKeyboard_UpdateTouchHold(void) {
    s16 rect[4];
    s32 i;

    if (!DWCUtilInput_IsTouchHeld(kDWCUtilScreenRect)) {
        goto fail;
    }
    for (i = 0; i < 0x2f; i++) {
        DWCUtilRect_SetPosSize((u8 *)&kKeyPositions_util_keyboard[i], kKeySize_util_keyboard, (u8 *)rect);
        if (DWCUtilInput_IsTouchHeld((u8 *)rect)) {
            if ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->touchedKey != i) {
                goto fail;
            }
            DWCUtilKeyboard_SetHighlightedKey(i);
            goto clear;
        }
    }
    for (i = 2; i < 4; i++) {
        DWCUtilRect_SetPosSize((u8 *)&kModKeyPositions_util_keyboard[i], (u8 *)&kModKeySizes_util_keyboard[i], (u8 *)rect);
        if (DWCUtilInput_IsTouchHeld((u8 *)rect)) {
            if ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->touchedKey != i + 0x2f) {
                goto fail;
            }
            DWCUtilKeyboard_SetHighlightedKey(i + 0x2f);
            if (i == 3) {
                (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->eraseHoldFrames++;
                if ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->eraseHoldFrames >= 0x28) {
                    if ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->isEraseEnabled == 0) {
                        DWCUtilSound_PlaySe(9);
                        (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->touchedKey = -1;
                        return;
                    }
                    (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->pressedChar = 0x80;
                    (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->eraseHoldFrames -= 7;
                }
            }
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCUtilRect_SetPosSize((u8 *)&kButtonPositions_util_keyboard[i], kButtonSize_util_keyboard, (u8 *)rect);
        if (DWCUtilInput_IsTouchHeld((u8 *)rect)) {
            if ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->touchedKey != i + 0x33) {
                goto fail;
            }
            DWCUtilKeyboard_SetHighlightedKey(i + 0x33);
            goto clear;
        }
    }
fail:
    DWCUtilKeyboard_SetHighlightedKey(-1);
clear:
    (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->eraseHoldFrames = 0;
}

void DWCUtilKeyboard_SetHighlightedKey(s32 p0) {
    if ((s32)p0 != *(s8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_keyboard) + 0x11f)) {
        DWCUtilKeyboard_SetKeyHighlight(p0, 1);
        DWCUtilKeyboard_SetKeyHighlight(*(s8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_keyboard) + 0x11f), 0);
        *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_keyboard) + 0x11f) = p0;
    }
}

void DWCUtilKeyboard_UpdateButtons(void)
{
    int sel;

    if (DWCUtilInput_IsKeyRepeated(0x20)) {
        DWCUtilKeyboard_MoveCursor(0);
    }
    if (DWCUtilInput_IsKeyRepeated(0x40)) {
        DWCUtilKeyboard_MoveCursor(1);
    }
    if (DWCUtilInput_IsKeyRepeated(0x10)) {
        DWCUtilKeyboard_MoveCursor(2);
    }
    if (DWCUtilInput_IsKeyRepeated(0x80)) {
        DWCUtilKeyboard_MoveCursor(3);
    }
    if (DWCUtilInput_IsKeyPressed(1)) {
        sel = (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey;
        if (sel < 0x2f) {
            if ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->isTypeEnabled == 0) {
                DWCUtilSound_PlaySe(9);
                return;
            }
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->pressedChar = kPageCodes_util_keyboard[(*(DWCUtilKeyboard * *)&sWork_util_keyboard)->page][sel];
            if ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->page == 1) {
                DWCUtilKeyboard_SetPage(0);
            }
            return;
        }
        if (sel - 0x2f < 4) {
            switch (sel - 0x2f) {
            case 0:
                DWCUtilKeyboard_ToggleCapsLock();
                return;
            case 1:
                DWCUtilKeyboard_ToggleShift();
                return;
            case 2:
                if ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->isTypeEnabled == 0) {
                    DWCUtilSound_PlaySe(9);
                    return;
                }
                break;
            case 3:
                if ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->isEraseEnabled == 0) {
                    DWCUtilSound_PlaySe(9);
                    return;
                }
                break;
            }
            if ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->page == 1) {
                DWCUtilKeyboard_SetPage(0);
            }
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->pressedChar = kModKeyCodes_util_keyboard[sel - 0x2f];
            return;
        }
        (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->pressedChar = kButtonCodes_util_keyboard[sel - 0x33];
    }
    if (DWCUtilInput_IsKeyRepeated(2)) {
        if ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->isEraseEnabled == 0) {
            if ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->isEraseErrorPlayed == 0) {
                DWCUtilSound_PlaySe(9);
                (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->isEraseErrorPlayed = 1;
            }
            return;
        }
        (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->pressedChar = 0x80;
    } else if (DWCUtilInput_IsKeyReleased(2)) {
        (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->isEraseErrorPlayed = 0;
    }
    if (DWCUtilInput_IsKeyPressed(0x400)) {
        DWCUtilKeyboard_ToggleCapsLock();
    }
    if (DWCUtilInput_IsKeyPressed(0x800)) {
        DWCUtilKeyboard_ToggleShift();
    }
}
#pragma thumb reset

static inline void SetObjPos_0207d77c(GXOamAttr *o, int x, int y)
{
    o->attr01 = (o->attr01 & 0xfe00ff00) | (u8)y | ((x & 0x1ff) << 16);
}

#pragma thumb on
void DWCUtilKeyboard_SetRowPosition(int page, int row, int y)
{
    UnkCnt_0207d77c n0 = kRowKeyCounts_util_keyboard;
    UnkCnt_0207d77c n1 = kRowModKeyCounts_util_keyboard;
    UnkCnt_0207d77c n2 = kRowButtonCounts_util_keyboard;
    int idx;
    int i;
    int m;

    for (i = 0, idx = row * 12; i < ((u8 *)&n0)[row]; i++, idx++) {
        (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->keys[idx]->attr01 &= 0xc1fffcff;
        SetObjPos_0207d77c((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->keys[idx], kKeyPositions_util_keyboard[idx].x, y);
    }
    if (row < 4) {
        DWCUtilText_ArrangeObj((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->labelCanvases[page][row], kKeyPositions_util_keyboard[row * 12].x, y, (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->labelObjs[row], 2);
    }
    m = FX_ModS32(row + 3, 4);
    for (i = 0; i < ((u8 *)&n1)[row]; i++) {
        (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->modKeys[m]->attr01 &= 0xc1fffcff;
        SetObjPos_0207d77c((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->modKeys[m], kModKeyPositions_util_keyboard[m].x, y);
    }
    for (i = 0; i < ((u8 *)&n2)[row]; i++) {
        DWCUtilObj_SetEffect((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->buttons[i], -1, 0, 0);
        DWCUtilObj_SetPosition((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->buttons[i], -1, kButtonPositions_util_keyboard[i].x, y);
    }
}

void DWCUtilKeyboard_SetPage(int id) {
    int on[2];
    int i;
    on[1] = 0;
    on[0] = 0;
    (*(u8 * *)&sWork_util_keyboard)[0x11d] = id;
    for (i = 0; i < 4; i++) {
        DWCUtilKeyboard_SetRowPosition(id, i, kKeyPositions_util_keyboard[i * 12].y);
    }
    if (id == 2) {
        on[1] = 1;
    } else if (id == 1) {
        on[0] = 1;
    }
    DWCUtilKeyboard_SetKeyHighlight(0x2f, on[1]);
    DWCUtilKeyboard_SetKeyHighlight(0x30, on[0]);
}

static inline void setpal(GXOamAttr *o, int pal) {
    o->attr01 &= ~0xc00;
    o->attr2 = (o->attr2 & ~0xf000) | (pal << 12);
}

void DWCUtilKeyboard_SetKeyHighlight(int idx, int pal) {
    int j;
    if (idx < 0) {
        return;
    }
    if (idx < 0x2f) {
        setpal((*(UnkStruct_0212027c_DWCUtilKeyboard_SetKeyHighlight * *)&sWork_util_keyboard)->a[idx], kKeyPalettes_util_keyboard[pal]);
        return;
    }
    j = idx - 0x2f;
    if (j < 4) {
        setpal((*(UnkStruct_0212027c_DWCUtilKeyboard_SetKeyHighlight * *)&sWork_util_keyboard)->b[j], kKeyPalettes_util_keyboard[pal]);
        return;
    }
    DWCUtilObj_SetModeAndPalette((*(UnkStruct_0212027c_DWCUtilKeyboard_SetKeyHighlight * *)&sWork_util_keyboard)->c[idx - 0x33], -1, 0, kButtonPalettes_util_keyboard[pal]);
}

void DWCUtilKeyboard_UpdateCursor(void) {
    int c;
    switch ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey) {
    case 0x2f:
        c = 0x42;
        break;
    case 0x30:
        c = 0x41;
        break;
    case 0x31:
        c = 0x43;
        break;
    case 0x32:
        c = 0x41;
        break;
    case 0x33:
    case 0x34:
        c = 0x45;
        break;
    default:
        c = 0x40;
        break;
    }
    DWCUtilCell_CopyToOam(0, c, (u8 *)DWCUtilObj_GetOam((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursor, 0));
    DWCUtilObj_SetPriority((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursor, -1, 2);
    DWCUtilObj_SetPosition((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursor, -1, kCursorPositions_util_keyboard[(*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey].x0, data_020fd622[(*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey].x0);
}

void DWCUtilKeyboard_MoveCursor(int dir)
{
    int old;
    int cur;

    old = (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey;
    (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = kNavigation_util_keyboard[old][dir];
    cur = (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey;
    if (cur == 0x2e && dir == 3) {
        (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->previousKey = old;
    } else if (cur == 0x33 && (dir == 1 || dir == 3)) {
        (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->previousKey = old;
    } else if (cur == 0x34 && (dir == 1 || dir == 3)) {
        if (old != 0x2e) {
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->previousKey = old;
        }
    } else if (cur == -1) {
        if ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->previousKey == 0x23 || (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->previousKey == 0x32) {
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 0x23;
        } else {
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 0x22;
        }
    } else if (cur == -2) {
        switch ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->previousKey) {
        case 0:
        case 0x31:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 0x31;
            break;
        case 1:
        case 0x24:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 0x24;
            break;
        case 3:
        case 0x26:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 0x26;
            break;
        case 4:
        case 0x27:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 0x27;
            break;
        case 5:
        case 0x28:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 0x28;
            break;
        default:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 0x25;
            break;
        }
    } else if (cur == -3) {
        switch ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->previousKey) {
        case 6:
        case 0x29:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 0x29;
            break;
        case 7:
        case 0x2a:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 0x2a;
            break;
        case 9:
        case 0x2c:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 0x2c;
            break;
        case 10:
        case 0x2d:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 0x2d;
            break;
        case 11:
        case 0x22:
        case 0x23:
        case 0x32:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 0x2e;
            break;
        default:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 0x2b;
            break;
        }
    } else if (cur == -4) {
        switch ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->previousKey) {
        case 0:
        case 0x31:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 0;
            break;
        case 1:
        case 0x24:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 1;
            break;
        case 3:
        case 0x26:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 3;
            break;
        case 4:
        case 0x27:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 4;
            break;
        case 5:
        case 0x28:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 5;
            break;
        default:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 2;
            break;
        }
    } else if (cur == -5) {
        switch ((*(DWCUtilKeyboard * *)&sWork_util_keyboard)->previousKey) {
        case 6:
        case 0x29:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 6;
            break;
        case 7:
        case 0x2a:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 7;
            break;
        case 9:
        case 0x2c:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 9;
            break;
        case 10:
        case 0x2d:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 10;
            break;
        case 11:
        case 0x22:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 11;
            break;
        case 0x23:
        case 0x32:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 0x32;
            break;
        default:
            (*(DWCUtilKeyboard * *)&sWork_util_keyboard)->cursorKey = 8;
            break;
        }
    }
    DWCUtilKeyboard_UpdateCursor();
    DWCUtilSound_PlaySe(8);
}

/* OBJ position from OAM attr0/1 (inlined SDK-style getter). The caller passes
   (u32 *)&int_local: the cast pins a 4-byte frame slot per local in dsi/1.1
   even though both locals end up in registers -> dead `sub sp,#8`. */

void DWCUtilKeyboard_SlideOutButtons(void *task) {
    int x;
    int y;
    GetObjPos_r1((const OamAttr_r1 *)DWCUtilObj_GetOam(*(void **)((*(u8 * *)&sWork_util_keyboard) + 0xfc), 0), (u32 *)&x, (u32 *)&y);
    y += 0xc;
    DWCUtilKeyboard_SetRowPosition((*(u8 * *)&sWork_util_keyboard)[0x11d], 4, y);
    if (y >= 0xc0) {
        DWCUtilTask_SetFunction(task, (s32)DWCUtilKeyboard_SlideOutRow3);
    }
}

static inline void GetObjPos_w179(const OamAttr_w179 *oam, u32 *x, u32 *y) {
    *x = (oam->attr01 & 0x01ff0000) >> 16;
    *y = oam->attr01 & 0xff;
}

void DWCUtilKeyboard_SlideOutRow3(void *task) {
    int x;
    int y;
    GetObjPos_w179(*(OamAttr_w179 **)((*(u8 * *)&sWork_util_keyboard) + 0xc0), (u32 *)&x, (u32 *)&y);
    y += 0xc;
    DWCUtilKeyboard_SetRowPosition((*(u8 * *)&sWork_util_keyboard)[0x11d], 3, y);
    if (y >= 0xc0) {
        DWCUtilTask_SetFunction(task, (s32)DWCUtilKeyboard_SlideOutRow2);
    }
}

void DWCUtilKeyboard_SlideOutRow2(void *task) {
    int x;
    int y;
    GetObjPos_w179(*(OamAttr_w179 **)((*(u8 * *)&sWork_util_keyboard) + 0x90), (u32 *)&x, (u32 *)&y);
    y += 0xc;
    DWCUtilKeyboard_SetRowPosition((*(u8 * *)&sWork_util_keyboard)[0x11d], 2, y);
    if (y >= 0xc0) {
        DWCUtilTask_SetFunction(task, (s32)DWCUtilKeyboard_SlideOutRow1);
    }
}

void DWCUtilKeyboard_SlideOutRow1(void *task) {
    int x;
    int y;
    GetObjPos_w179(*(OamAttr_w179 **)((*(u8 * *)&sWork_util_keyboard) + 0x60), (u32 *)&x, (u32 *)&y);
    y += 0xc;
    DWCUtilKeyboard_SetRowPosition((*(u8 * *)&sWork_util_keyboard)[0x11d], 1, y);
    if (y >= 0xc0) {
        DWCUtilTask_SetFunction(task, (s32)DWCUtilKeyboard_SlideOutRow0);
    }
}

void DWCUtilKeyboard_SlideOutRow0(void *task) {
    int x;
    int y;
    GetObjPos_w179(*(OamAttr_w179 **)((*(u8 * *)&sWork_util_keyboard) + 0x30), (u32 *)&x, (u32 *)&y);
    y += 0xc;
    DWCUtilKeyboard_SetRowPosition((*(u8 * *)&sWork_util_keyboard)[0x11d], 0, y);
    if (y >= 0xc0) {
        DWCUtilTask_SetFunction(task, (s32)DWCUtilKeyboard_Destroy);
    }
}

#pragma thumb reset

