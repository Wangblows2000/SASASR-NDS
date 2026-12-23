#include <nitro/types.h>
#include "libs/DWC/util/util_keypad.h"
#include "libs/DWC/util/util_ap_list.h"
#include "libs/DWC/util/util_cell.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_obj.h"
#include "libs/DWC/util/util_rect.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_task.h"
#include "libs/DWC/util/util_text.h"
#include "libs/NitroSystem/g2d/types.h"

typedef struct OamAttr_0207e7a8 OamAttr_0207e7a8;
typedef struct UnkStruct_0207e7a8 UnkStruct_0207e7a8;
typedef struct UnkStruct_02120280_DWCUtilKeypad_MoveCursor UnkStruct_02120280_DWCUtilKeypad_MoveCursor;
typedef struct UnkStruct_02120280_DWCUtilKeypad_Open UnkStruct_02120280_DWCUtilKeypad_Open;
typedef struct UnkStruct_02120280_DWCUtilKeypad_SetKeyHighlight UnkStruct_02120280_DWCUtilKeypad_SetKeyHighlight;
typedef struct UnkStruct_02120280_DWCUtilKeypad_SlideInButtons UnkStruct_02120280_DWCUtilKeypad_SlideInButtons;
typedef struct UnkStruct_02120280_DWCUtilKeypad_SlideInRow0 UnkStruct_02120280_DWCUtilKeypad_SlideInRow0;
typedef struct UnkStruct_02120280_DWCUtilKeypad_SlideInRow1 UnkStruct_02120280_DWCUtilKeypad_SlideInRow1;
typedef struct UnkStruct_02120280_DWCUtilKeypad_SlideInRow2 UnkStruct_02120280_DWCUtilKeypad_SlideInRow2;
typedef struct UnkStruct_02120280_DWCUtilKeypad_SlideInRow3 UnkStruct_02120280_DWCUtilKeypad_SlideInRow3;
typedef struct UnkStruct_02120280_DWCUtilKeypad_SlideOutButtons UnkStruct_02120280_DWCUtilKeypad_SlideOutButtons;
typedef struct UnkStruct_02120280_DWCUtilKeypad_SlideOutRow0 UnkStruct_02120280_DWCUtilKeypad_SlideOutRow0;
typedef struct UnkStruct_02120280_DWCUtilKeypad_SlideOutRow1 UnkStruct_02120280_DWCUtilKeypad_SlideOutRow1;
typedef struct UnkStruct_02120280_DWCUtilKeypad_SlideOutRow2 UnkStruct_02120280_DWCUtilKeypad_SlideOutRow2;
typedef struct UnkStruct_02120280_DWCUtilKeypad_SlideOutRow3 UnkStruct_02120280_DWCUtilKeypad_SlideOutRow3;
typedef struct UnkStruct_02120280_DWCUtilKeypad_UpdateCursor UnkStruct_02120280_DWCUtilKeypad_UpdateCursor;
typedef struct UnkStruct_02120280_DWCUtilKeypad_UpdateTouchHold UnkStruct_02120280_DWCUtilKeypad_UpdateTouchHold;

struct UnkStruct_02120280_DWCUtilKeypad_MoveCursor {
    u8 pad0[0x63];
    s8 x63;
    s8 x64;
};

struct UnkStruct_02120280_DWCUtilKeypad_Open {
    void *win[4];
    GXOamAttr *obj[10];
    GXOamAttr *obj2[2];
    void *spr[2];
    void *f48[4];
    void *f58;
    void *task;
    u8 f60;
    u8 f61;
    u8 f62;
    u8 f63;
    u8 f64;
    u8 f65;
    u8 f66;
    u8 f67;
    u8 f68;
    u8 f69[3];
};

struct UnkStruct_02120280_DWCUtilKeypad_SetKeyHighlight {
    u8 pad0[0x10];
    GXOamAttr *a[10];     /* 0x10 */
    GXOamAttr *b[2];      /* 0x38 */
    void *c[1];         /* 0x40 */
};

struct OamAttr_0207e7a8 { u32 attr01; u16 attr2; u16 attr3; };

struct UnkStruct_0207e7a8 {
    void *f0[4];               /* 0x00 */
    OamAttr_0207e7a8 *a[10];   /* 0x10 */
    OamAttr_0207e7a8 *b[2];    /* 0x38 */
    void *c[2];                /* 0x40 */
    void *f48[4];              /* 0x48 */
};

struct UnkStruct_02120280_DWCUtilKeypad_SlideInButtons { u8 pad0[0x40]; void *x40; };

struct UnkStruct_02120280_DWCUtilKeypad_SlideInRow0 { u8 pad0[0x10]; OamAttr_w179 *oam; };

struct UnkStruct_02120280_DWCUtilKeypad_SlideInRow1 { u8 pad0[0x1c]; OamAttr_r1 *oam; };

struct UnkStruct_02120280_DWCUtilKeypad_SlideInRow2 { u8 pad0[0x28]; OamAttr_w179 *oam; };

struct UnkStruct_02120280_DWCUtilKeypad_SlideInRow3 { u8 pad0[0x34]; OamAttr_w179 *oam; };

struct UnkStruct_02120280_DWCUtilKeypad_SlideOutButtons { u8 pad0[0x40]; void *obj; };

struct UnkStruct_02120280_DWCUtilKeypad_SlideOutRow0 { u8 pad0[0x10]; OamAttr_r1 *oam; };

struct UnkStruct_02120280_DWCUtilKeypad_SlideOutRow1 { u8 pad0[0x1c]; OamAttr_r1 *oam; };

struct UnkStruct_02120280_DWCUtilKeypad_SlideOutRow2 { u8 pad0[0x28]; OamAttr_r1 *oam; };

struct UnkStruct_02120280_DWCUtilKeypad_SlideOutRow3 { u8 pad0[0x34]; OamAttr_r1 *oam; };

struct UnkStruct_02120280_DWCUtilKeypad_UpdateCursor {
    u8 pad0[0x58];
    void *x58;
    u8 pad5c[0x63 - 0x5c];
    s8 x63;
};

struct UnkStruct_02120280_DWCUtilKeypad_UpdateTouchHold {
    u8 pad0[0x60];
    u8 x60;
    s8 x61;
    u8 pad62[3];
    u8 x65;
    u8 x66;
};

#pragma thumb on
void DWCUtilKeypad_Open(void)
{
    u16 rect[4];
    u32 tmp;
    u16 text[2];
    int i;
    int idx;
    int k;
    void *w;

    *(UnkRect3_0207def4 *)rect = data_020fd8cc;
    *(volatile u16 *)&rect[2] = 0x1c;
    rect[3] = 0x14;
    (*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad) = ((void * (*)(u32, u32))DWCUtilHeap_Alloc)(sizeof(UnkStruct_02120280_DWCUtilKeypad_Open), 4);
    (*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->f60 = 0x1f;
    (*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->f63 = 0;
    (*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->f66 = 1;
    (*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->f67 = 1;
    (*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->f68 = 1;
    for (i = 0; i < 10; i++) {
        (*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->obj[i] = (GXOamAttr *)DWCUtilCell_CreateOam(0, 0x36);
        (*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->obj[i]->attr01 = ((*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->obj[i]->attr01 & 0xc1fffcff) | 0x200;
        (*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->obj[i]->attr2 = ((*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->obj[i]->attr2 & ~0xc00) | 0xc00;
    }
    for (i = 0; i < 2; i++) {
        (*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->obj2[i] = (GXOamAttr *)DWCUtilCell_CreateOam(0, kExtraKeyCells_util_keypad[i]);
        (*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->obj2[i]->attr01 = ((*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->obj2[i]->attr01 & 0xc1fffcff) | 0x200;
        (*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->obj2[i]->attr2 = ((*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->obj2[i]->attr2 & ~0xc00) | 0xc00;
    }
    for (i = 0; i < 2; i++) {
        (*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->spr[i] = DWCUtilCell_CreateObj(0, kButtonCells_util_keypad[i], 1);
        DWCUtilObj_SetEffect((*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->spr[i], -1, 0x200, 0);
        DWCUtilObj_SetPriority((*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->spr[i], -1, 3);
    }
    text[1] = 0;
    for (i = 0; i < 4; i++) {
        w = DWCUtilText_CreateObjCanvas(0, 0xc, 4, 0, &tmp, 0);
        k = 0;
        (*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->win[i] = w;
        rect[0] = 0;
        idx = i * 3;
        for (; k < 3; k++, idx++) {
            text[0] = kKeyLabels_util_keypad[idx];
            DWCUtilText_DrawTextRect((*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->win[i], rect[0], rect[1], rect[2], rect[3], 2, 0x480, (s32)text);
            rect[0] += 0x20;
        }
        (*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->f48[i] = ((void * (*)(int, u32, int))DWCUtilObj_Create)(0, tmp, 0);
    }
    (*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->f58 = DWCUtilCell_CreateObj(0, 0x44, 1);
    DWCUtilObj_SetEffect((*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->f58, -1, 0x200, 0);
    DWCUtilObj_SetPriority((*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->f58, -1, 2);
    (*(UnkStruct_02120280_DWCUtilKeypad_Open * *)&sWork_util_keypad)->task = ((void * (*)(int, void (*)(void *), int, int))DWCUtilTask_Add)(0, DWCUtilKeypad_SlideInRow0, 0, 0x78);
    DWCUtilKeypad_SetRowPosition(0, 0xc0);
}

void DWCUtilKeypad_Close(void) {
    DWCUtilObj_Destroy((DWCUtilObj *)*(u32 *)((u8 *)*(u32 *)((u8 *)&sWork_util_keypad) + 0x58));
    DWCUtilTask_SetFunction((u8 *)*(u32 *)((u8 *)*(u32 *)((u8 *)&sWork_util_keypad) + 0x5c), (u32)DWCUtilKeypad_SlideOutButtons);
}

s32 DWCUtilKeypad_GetPressedCode(void) {
    return *(u8 *)(*(u32 *)((u8 *)&sWork_util_keypad) + 0x60);
}

void DWCUtilKeypad_SetEraseEnabled(s32 p0) {
    *(u8 *)(*(u32 *)((u8 *)&sWork_util_keypad) + 0x66) = p0;
}

void DWCUtilKeypad_SetTypeEnabled(s32 p0) {
    *(u8 *)(*(u32 *)((u8 *)&sWork_util_keypad) + 0x67) = p0;
}

void DWCUtilKeypad_SetNextEnabled(s32 p0) {
    *(u8 *)(*(u32 *)((u8 *)&sWork_util_keypad) + 0x68) = p0;
}

s32 DWCUtilKeypad_IsOpen(void) {
    if (*(u32 *)((u8 *)&sWork_util_keypad) != 0) {
        return 1;
    }
    return 0;
}

static inline void GetObjPos_w179(const OamAttr_w179 *oam, u32 *x, u32 *y) {
    *x = (oam->attr01 & 0x01ff0000) >> 16;
    *y = oam->attr01 & 0xff;
}

void DWCUtilKeypad_SlideInRow0(void *task) {
    int x;
    int y;
    GetObjPos_w179((*(UnkStruct_02120280_DWCUtilKeypad_SlideInRow0 * *)&sWork_util_keypad)->oam, (u32 *)&x, (u32 *)&y);
    y -= 0xc;
    if (y > 0x4c) {
        DWCUtilKeypad_SetRowPosition(0, y);
        return;
    }
    DWCUtilKeypad_SetRowPosition(0, 0x4c);
    DWCUtilKeypad_SetRowPosition(1, 0xc0);
    DWCUtilTask_SetFunction(task, (s32)DWCUtilKeypad_SlideInRow1);
}

/* OBJ position from OAM attr0/1 (inlined SDK-style getter). The caller passes
   (u32 *)&int_local: the cast pins a 4-byte frame slot per local in dsi/1.1
   even though both locals end up in registers -> dead `sub sp,#8`. */
static inline void GetObjPos_r1(const OamAttr_r1 *oam, u32 *x, u32 *y) {
    *x = (oam->attr01 & 0x01ff0000) >> 16;
    *y = oam->attr01 & 0xff;
}

void DWCUtilKeypad_SlideInRow1(void *task) {
    int x;
    int y;
    GetObjPos_r1((*(UnkStruct_02120280_DWCUtilKeypad_SlideInRow1 * *)&sWork_util_keypad)->oam, (u32 *)&x, (u32 *)&y);
    y -= 0xc;
    if (y > 0x63) {
        DWCUtilKeypad_SetRowPosition(1, y);
        return;
    }
    DWCUtilKeypad_SetRowPosition(1, 0x63);
    DWCUtilKeypad_SetRowPosition(2, 0xc0);
    DWCUtilTask_SetFunction(task, (s32)DWCUtilKeypad_SlideInRow2);
}

void DWCUtilKeypad_SlideInRow2(void *task) {
    int x;
    int y;
    GetObjPos_w179((*(UnkStruct_02120280_DWCUtilKeypad_SlideInRow2 * *)&sWork_util_keypad)->oam, (u32 *)&x, (u32 *)&y);
    y -= 0xc;
    if (y > 0x7a) {
        DWCUtilKeypad_SetRowPosition(2, y);
        return;
    }
    DWCUtilKeypad_SetRowPosition(2, 0x7a);
    DWCUtilKeypad_SetRowPosition(3, 0xc0);
    DWCUtilTask_SetFunction(task, (s32)DWCUtilKeypad_SlideInRow3);
}

void DWCUtilKeypad_SlideInRow3(void *task) {
    int x;
    int y;
    GetObjPos_w179((*(UnkStruct_02120280_DWCUtilKeypad_SlideInRow3 * *)&sWork_util_keypad)->oam, (u32 *)&x, (u32 *)&y);
    y -= 0xc;
    if (y > 0x91) {
        DWCUtilKeypad_SetRowPosition(3, y);
        return;
    }
    DWCUtilKeypad_SetRowPosition(3, 0x91);
    DWCUtilKeypad_SetRowPosition(4, 0xc0);
    DWCUtilTask_SetFunction(task, (s32)DWCUtilKeypad_SlideInButtons);
}

void DWCUtilKeypad_SlideInButtons(void *task) {
    int x;
    int y;
    DWCUtilObj_GetPosition((*(UnkStruct_02120280_DWCUtilKeypad_SlideInButtons * *)&sWork_util_keypad)->x40, 0, (u8 *)&x, (u8 *)&y);
    y -= 0xc;
    if (y > 0xaa) {
        DWCUtilKeypad_SetRowPosition(4, y);
        return;
    }
    DWCUtilKeypad_SetRowPosition(4, 0xaa);
    DWCUtilKeypad_UpdateCursor();
    DWCUtilTask_SetFunction(task, (s32)((void (*)(void *))DWCUtilKeypad_Update));
}

void DWCUtilKeypad_Update(void) {
    DWCUtilKeypad_UpdateTouchStart();
    DWCUtilKeypad_UpdateTouchEnd();
    DWCUtilKeypad_UpdateTouchHold();
    DWCUtilKeypad_UpdateButtons();
}

void DWCUtilKeypad_UpdateTouchStart(void) {
    s16 rect[4];
    s32 i;

    if (!DWCUtilInput_IsTouchPressed(kDWCUtilScreenRect)) {
        return;
    }
    sWork_util_keypad->x61 = -1;
    for (i = 0; i < 10; i++) {
        DWCUtilRect_SetPosSize((u8 *)&kKeyPositions_util_keypad[i], kKeySize_util_keypad, (u8 *)rect);
        if (DWCUtilInput_IsTouchPressed((u8 *)rect)) {
            if (sWork_util_keypad->x67 == 0) {
                DWCUtilSound_PlaySe(9);
                return;
            }
            DWCUtilSound_PlaySe(0);
            sWork_util_keypad->x61 = i;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCUtilRect_SetPosSize((u8 *)&kExtraKeyPositions_util_keypad[i], kExtraKeySize_util_keypad, (u8 *)rect);
        if (DWCUtilInput_IsTouchPressed((u8 *)rect)) {
            if ((i == 0 && sWork_util_keypad->x66 == 0) || (i == 1 && sWork_util_keypad->x68 == 0)) {
                DWCUtilSound_PlaySe(9);
                return;
            }
            DWCUtilSound_PlaySe(0);
            sWork_util_keypad->x61 = i + 10;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCUtilRect_SetPosSize((u8 *)&kButtonPositions_util_keypad[i], kButtonSize_util_keypad, (u8 *)rect);
        if (DWCUtilInput_IsTouchPressed((u8 *)rect)) {
            DWCUtilSound_PlaySe(0);
            sWork_util_keypad->x61 = i + 12;
            return;
        }
    }
}

void DWCUtilKeypad_UpdateTouchEnd(void) {
    s16 rect[4];
    s32 i;

    sWork_util_keypad->x60 = 0;
    if (!DWCUtilInput_IsTouchReleased(kDWCUtilScreenRect)) {
        return;
    }
    for (i = 0; i < 10; i++) {
        DWCUtilRect_SetPosSize((u8 *)&kKeyPositions_util_keypad[i], kKeySize_util_keypad, (u8 *)rect);
        if (DWCUtilInput_IsTouchReleased((u8 *)rect)) {
            if (sWork_util_keypad->x61 != i) {
                return;
            }
            sWork_util_keypad->x60 = kKeyCodes_util_keypad[i];
            sWork_util_keypad->x63 = i;
            DWCUtilKeypad_UpdateCursor();
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCUtilRect_SetPosSize((u8 *)&kExtraKeyPositions_util_keypad[i], kExtraKeySize_util_keypad, (u8 *)rect);
        if (DWCUtilInput_IsTouchReleased((u8 *)rect)) {
            if (sWork_util_keypad->x61 != i + 10) {
                return;
            }
            sWork_util_keypad->x60 = kExtraKeyCodes_util_keypad[i];
            sWork_util_keypad->x63 = i + 10;
            DWCUtilKeypad_UpdateCursor();
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCUtilRect_SetPosSize((u8 *)&kButtonPositions_util_keypad[i], kButtonSize_util_keypad, (u8 *)rect);
        if (DWCUtilInput_IsTouchReleased((u8 *)rect)) {
            if (sWork_util_keypad->x61 != i + 12) {
                return;
            }
            sWork_util_keypad->x60 = kButtonCodes_util_keypad[i];
            sWork_util_keypad->x63 = i + 12;
            DWCUtilKeypad_UpdateCursor();
            return;
        }
    }
}

void DWCUtilKeypad_UpdateTouchHold(void) {
    s16 rect[4];
    s32 i;

    if (!DWCUtilInput_IsTouchHeld(kDWCUtilScreenRect)) {
        goto fail;
    }
    for (i = 0; i < 10; i++) {
        DWCUtilRect_SetPosSize((u8 *)&kKeyPositions_util_keypad[i], kKeySize_util_keypad, (u8 *)rect);
        if (DWCUtilInput_IsTouchHeld((u8 *)rect)) {
            if ((*(UnkStruct_02120280_DWCUtilKeypad_UpdateTouchHold * *)&sWork_util_keypad)->x61 != i) {
                goto fail;
            }
            DWCUtilKeypad_SetHighlightedKey(i);
            goto clear;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCUtilRect_SetPosSize((u8 *)&kExtraKeyPositions_util_keypad[i], kExtraKeySize_util_keypad, (u8 *)rect);
        if (DWCUtilInput_IsTouchHeld((u8 *)rect)) {
            if ((*(UnkStruct_02120280_DWCUtilKeypad_UpdateTouchHold * *)&sWork_util_keypad)->x61 != i + 10) {
                goto fail;
            }
            DWCUtilKeypad_SetHighlightedKey(i + 10);
            if (i != 0) {
                goto clear;
            }
            (*(UnkStruct_02120280_DWCUtilKeypad_UpdateTouchHold * *)&sWork_util_keypad)->x65++;
            if ((*(UnkStruct_02120280_DWCUtilKeypad_UpdateTouchHold * *)&sWork_util_keypad)->x65 >= 0x28) {
                if ((*(UnkStruct_02120280_DWCUtilKeypad_UpdateTouchHold * *)&sWork_util_keypad)->x66 == 0) {
                    DWCUtilSound_PlaySe(9);
                    (*(UnkStruct_02120280_DWCUtilKeypad_UpdateTouchHold * *)&sWork_util_keypad)->x61 = -1;
                    return;
                }
                (*(UnkStruct_02120280_DWCUtilKeypad_UpdateTouchHold * *)&sWork_util_keypad)->x60 = 0x10;
                (*(UnkStruct_02120280_DWCUtilKeypad_UpdateTouchHold * *)&sWork_util_keypad)->x65 -= 7;
            }
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCUtilRect_SetPosSize((u8 *)&kButtonPositions_util_keypad[i], kButtonSize_util_keypad, (u8 *)rect);
        if (DWCUtilInput_IsTouchHeld((u8 *)rect)) {
            if ((*(UnkStruct_02120280_DWCUtilKeypad_UpdateTouchHold * *)&sWork_util_keypad)->x61 != i + 12) {
                goto fail;
            }
            DWCUtilKeypad_SetHighlightedKey(i + 12);
            goto clear;
        }
    }
fail:
    DWCUtilKeypad_SetHighlightedKey(-1);
clear:
    (*(UnkStruct_02120280_DWCUtilKeypad_UpdateTouchHold * *)&sWork_util_keypad)->x65 = 0;
}

void DWCUtilKeypad_SetHighlightedKey(s32 p0) {
    if ((s32)p0 != *(s8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_keypad) + 0x62)) {
        DWCUtilKeypad_SetKeyHighlight(p0, 1);
        DWCUtilKeypad_SetKeyHighlight(*(s8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_keypad) + 0x62), 0);
        *(u8 *)(*(u32 *)((u8 *)&sWork_util_keypad) + 0x62) = p0;
    }
}

void DWCUtilKeypad_UpdateButtons(void) {
    if (DWCUtilInput_IsKeyRepeated(0x20)) {
        DWCUtilKeypad_MoveCursor(0);
    }
    if (DWCUtilInput_IsKeyRepeated(0x40)) {
        DWCUtilKeypad_MoveCursor(1);
    }
    if (DWCUtilInput_IsKeyRepeated(0x10)) {
        DWCUtilKeypad_MoveCursor(2);
    }
    if (DWCUtilInput_IsKeyRepeated(0x80)) {
        DWCUtilKeypad_MoveCursor(3);
    }
    if (DWCUtilInput_IsKeyPressed(1)) {
        UnkStruct_02120280_DWCUtilKeypad_UpdateButtons *p = sWork_util_keypad;
        s32 n = p->x63;
        if (n < 10) {
            if (p->x67 != 0) {
                p->x60 = kKeyCodes_util_keypad[n];
            } else {
                DWCUtilSound_PlaySe(9);
            }
            return;
        } else if (n - 10 < 2) {
            if ((n - 10 == 0 && p->x66 == 0) || (n - 10 == 1 && p->x68 == 0)) {
                DWCUtilSound_PlaySe(9);
                return;
            }
            p->x60 = kExtraKeyCodes_util_keypad[(u32)(n - 10)];
            return;
        } else {
            p->x60 = kButtonCodes_util_keypad[(u32)(n - 12)];
        }
    }
    if (DWCUtilInput_IsKeyRepeated(2)) {
        if (sWork_util_keypad->x66 == 0) {
            if (sWork_util_keypad->x69 == 0) {
                DWCUtilSound_PlaySe(9);
                sWork_util_keypad->x69 = 1;
            }
            return;
        }
        sWork_util_keypad->x60 = 0x10;
    } else if (DWCUtilInput_IsKeyReleased(2)) {
        sWork_util_keypad->x69 = 0;
    }
}

#pragma thumb reset

#pragma optimization_level 3
#pragma thumb on

static inline void ClrEffect_0207e7a8(OamAttr_0207e7a8 *o) {
    o->attr01 &= ~0x3e000300;
}

static inline void SetPos_0207e7a8(OamAttr_0207e7a8 *o, int x, int y) {
    o->attr01 = (o->attr01 & ~0x01ff00ff) | (u8)y | ((x & 0x1ff) << 16);
}

void DWCUtilKeypad_SetRowPosition(int idx, int y) {
    B5_0207e7a8 na = kRowKeyCounts_util_keypad;
    B5_0207e7a8 nb = kRowExtraKeyCounts_util_keypad;
    B5_0207e7a8 nc = kRowButtonCounts_util_keypad;
    int k;
    int i;
    int b;
    i = 0;
    b = idx * 3;
    k = b;
    for (; i < na.v[idx]; i++, k++) {
        ClrEffect_0207e7a8((*(UnkStruct_0207e7a8 * *)&sWork_util_keypad)->a[k]);
        SetPos_0207e7a8((*(UnkStruct_0207e7a8 * *)&sWork_util_keypad)->a[k], kKeyPositions_util_keypad[k].x, y);
    }
    if (idx < 4) {
        DWCUtilText_ArrangeObj((*(UnkStruct_0207e7a8 * *)&sWork_util_keypad)->f0[idx], kKeyPositions_util_keypad[b].x, y, (*(UnkStruct_0207e7a8 * *)&sWork_util_keypad)->f48[idx], 2);
    }
    for (i = 0; i < nb.v[idx]; i++) {
        ClrEffect_0207e7a8((*(UnkStruct_0207e7a8 * *)&sWork_util_keypad)->b[i]);
        SetPos_0207e7a8((*(UnkStruct_0207e7a8 * *)&sWork_util_keypad)->b[i], kExtraKeyPositions_util_keypad[i].x, y);
    }
    for (i = 0; i < nc.v[idx]; i++) {
        DWCUtilObj_SetEffect((*(UnkStruct_0207e7a8 * *)&sWork_util_keypad)->c[i], -1, 0, 0);
        DWCUtilObj_SetPosition((*(UnkStruct_0207e7a8 * *)&sWork_util_keypad)->c[i], -1, kButtonPositions_util_keypad[i].x, y);
    }
}

#pragma thumb reset
#pragma optimization_level reset

#pragma thumb on

static inline void setpal(GXOamAttr *o, int pal) {
    o->attr01 &= ~0xc00;
    o->attr2 = (o->attr2 & ~0xf000) | (pal << 12);
}

void DWCUtilKeypad_SetKeyHighlight(int idx, int pal) {
    int j;
    if (idx < 0) {
        return;
    }
    if (idx < 10) {
        setpal((*(UnkStruct_02120280_DWCUtilKeypad_SetKeyHighlight * *)&sWork_util_keypad)->a[idx], kKeyPalettes_util_keypad[pal]);
        return;
    }
    j = idx - 10;
    if (j < 2) {
        setpal((*(UnkStruct_02120280_DWCUtilKeypad_SetKeyHighlight * *)&sWork_util_keypad)->b[j], kKeyPalettes_util_keypad[pal]);
        return;
    }
    DWCUtilObj_SetModeAndPalette((*(UnkStruct_02120280_DWCUtilKeypad_SetKeyHighlight * *)&sWork_util_keypad)->c[idx - 12], -1, 0, kButtonPalettes_util_keypad[pal]);
}

void DWCUtilKeypad_UpdateCursor(void) {
    int c = 0x44;
    if ((*(UnkStruct_02120280_DWCUtilKeypad_UpdateCursor * *)&sWork_util_keypad)->x63 > 11) {
        c = 0x45;
    }
    DWCUtilCell_CopyToOam(0, c, (u8 *)DWCUtilObj_GetOam((*(UnkStruct_02120280_DWCUtilKeypad_UpdateCursor * *)&sWork_util_keypad)->x58, 0));
    DWCUtilObj_SetPriority((*(UnkStruct_02120280_DWCUtilKeypad_UpdateCursor * *)&sWork_util_keypad)->x58, -1, 2);
    DWCUtilObj_SetPosition((*(UnkStruct_02120280_DWCUtilKeypad_UpdateCursor * *)&sWork_util_keypad)->x58, -1, kCursorPositions_util_keypad[(*(UnkStruct_02120280_DWCUtilKeypad_UpdateCursor * *)&sWork_util_keypad)->x63].x0, data_020fd846[(*(UnkStruct_02120280_DWCUtilKeypad_UpdateCursor * *)&sWork_util_keypad)->x63].x0);
}

void DWCUtilKeypad_MoveCursor(int dir) {
    s8 old = (*(UnkStruct_02120280_DWCUtilKeypad_MoveCursor * *)&sWork_util_keypad)->x63;
    (*(UnkStruct_02120280_DWCUtilKeypad_MoveCursor * *)&sWork_util_keypad)->x63 = kNavigation_util_keypad[old][dir];
    if ((*(UnkStruct_02120280_DWCUtilKeypad_MoveCursor * *)&sWork_util_keypad)->x63 == 13 && (dir == 1 || dir == 3)) {
        (*(UnkStruct_02120280_DWCUtilKeypad_MoveCursor * *)&sWork_util_keypad)->x64 = old;
    } else if ((*(UnkStruct_02120280_DWCUtilKeypad_MoveCursor * *)&sWork_util_keypad)->x63 == -1) {
        if ((*(UnkStruct_02120280_DWCUtilKeypad_MoveCursor * *)&sWork_util_keypad)->x64 == 1 || (*(UnkStruct_02120280_DWCUtilKeypad_MoveCursor * *)&sWork_util_keypad)->x64 == 10) {
            (*(UnkStruct_02120280_DWCUtilKeypad_MoveCursor * *)&sWork_util_keypad)->x63 = 10;
        } else {
            (*(UnkStruct_02120280_DWCUtilKeypad_MoveCursor * *)&sWork_util_keypad)->x63 = 11;
        }
    } else if ((*(UnkStruct_02120280_DWCUtilKeypad_MoveCursor * *)&sWork_util_keypad)->x63 == -2) {
        if ((*(UnkStruct_02120280_DWCUtilKeypad_MoveCursor * *)&sWork_util_keypad)->x64 == 1 || (*(UnkStruct_02120280_DWCUtilKeypad_MoveCursor * *)&sWork_util_keypad)->x64 == 10) {
            (*(UnkStruct_02120280_DWCUtilKeypad_MoveCursor * *)&sWork_util_keypad)->x63 = 1;
        } else {
            (*(UnkStruct_02120280_DWCUtilKeypad_MoveCursor * *)&sWork_util_keypad)->x63 = 2;
        }
    }
    DWCUtilKeypad_UpdateCursor();
    DWCUtilSound_PlaySe(8);
}

void DWCUtilKeypad_SlideOutButtons(void *task) {
    int x;
    int y;
    GetObjPos_w179((const OamAttr_w179 *)DWCUtilObj_GetOam((*(UnkStruct_02120280_DWCUtilKeypad_SlideOutButtons * *)&sWork_util_keypad)->obj, 0), (u32 *)&x, (u32 *)&y);
    y += 0xc;
    DWCUtilKeypad_SetRowPosition(4, y);
    if (y >= 0xc0) {
        DWCUtilTask_SetFunction(task, (s32)DWCUtilKeypad_SlideOutRow3);
    }
}

/* OBJ position from OAM attr0/1 (inlined SDK-style getter). The caller passes
   (u32 *)&int_local: the cast pins a 4-byte frame slot per local in dsi/1.1
   even though both locals end up in registers -> dead `sub sp,#8`. */

void DWCUtilKeypad_SlideOutRow3(void *task) {
    int x;
    int y;
    GetObjPos_r1((*(UnkStruct_02120280_DWCUtilKeypad_SlideOutRow3 * *)&sWork_util_keypad)->oam, (u32 *)&x, (u32 *)&y);
    y += 0xc;
    DWCUtilKeypad_SetRowPosition(3, y);
    if (y >= 0xc0) {
        DWCUtilTask_SetFunction(task, (s32)DWCUtilKeypad_SlideOutRow2);
    }
}

/* OBJ position from OAM attr0/1 (inlined SDK-style getter). The caller passes
   (u32 *)&int_local: the cast pins a 4-byte frame slot per local in dsi/1.1
   even though both locals end up in registers -> dead `sub sp,#8`. */

void DWCUtilKeypad_SlideOutRow2(void *task) {
    int x;
    int y;
    GetObjPos_r1((*(UnkStruct_02120280_DWCUtilKeypad_SlideOutRow2 * *)&sWork_util_keypad)->oam, (u32 *)&x, (u32 *)&y);
    y += 0xc;
    DWCUtilKeypad_SetRowPosition(2, y);
    if (y >= 0xc0) {
        DWCUtilTask_SetFunction(task, (s32)DWCUtilKeypad_SlideOutRow1);
    }
}

/* OBJ position from OAM attr0/1 (inlined SDK-style getter). The caller passes
   (u32 *)&int_local: the cast pins a 4-byte frame slot per local in dsi/1.1
   even though both locals end up in registers -> dead `sub sp,#8`. */

void DWCUtilKeypad_SlideOutRow1(void *task) {
    int x;
    int y;
    GetObjPos_r1((*(UnkStruct_02120280_DWCUtilKeypad_SlideOutRow1 * *)&sWork_util_keypad)->oam, (u32 *)&x, (u32 *)&y);
    y += 0xc;
    DWCUtilKeypad_SetRowPosition(1, y);
    if (y >= 0xc0) {
        DWCUtilTask_SetFunction(task, (s32)DWCUtilKeypad_SlideOutRow0);
    }
}

/* OBJ position from OAM attr0/1 (inlined SDK-style getter). The caller passes
   (u32 *)&int_local: the cast pins a 4-byte frame slot per local in dsi/1.1
   even though both locals end up in registers -> dead `sub sp,#8`. */

void DWCUtilKeypad_SlideOutRow0(void *task) {
    int x;
    int y;
    GetObjPos_r1((*(UnkStruct_02120280_DWCUtilKeypad_SlideOutRow0 * *)&sWork_util_keypad)->oam, (u32 *)&x, (u32 *)&y);
    y += 0xc;
    DWCUtilKeypad_SetRowPosition(0, y);
    if (y >= 0xc0) {
        DWCUtilTask_SetFunction(task, (s32)DWCUtilKeypad_Destroy);
    }
}

#pragma thumb reset

