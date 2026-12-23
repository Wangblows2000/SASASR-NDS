#include <nitro/types.h>
#include "base.h"

typedef struct DWCUtilSelectMethodWork DWCUtilSelectMethodWork;
typedef struct Rect16 Rect16;
typedef struct W62RectField W62RectField;

struct DWCUtilSelectMethodWork {
    /* 000 */ s8 lowerItem;  /* last item of the lower row, target of table value -2; never 0 */
    /* 001 */ s8 item;  /* DWCUtilMethod under the cursor; kept between visits */
    /* 002 */ u8 isDecided;  /* 1 = OK, 0 = back to the connection list */
    /* 003 */ u8 pad_3;
    /* 004 */ void *highlightPalette;  /* ybBgStep21.ncl, freed with DWCUtilFile_Unload */
};

struct Rect16 {
    /* 000 */ u16 left;
    /* 002 */ u16 top;
    /* 004 */ u16 right;
    /* 006 */ u16 bottom;
};

struct W62RectField {
    u16 v;
    u16 pad[3];
};

/* 4x4 table of 8-byte rects at 0x020fdcc4; each u16 field is its own data_ symbol */

extern W62RectField kItemCursorRects_util_select_method[][4];
extern W62RectField data_020fdcc6[][4];
extern W62RectField data_020fdcc8[][4];
extern W62RectField data_020fdcca[][4];

void DWCUtilCursor_ShowBox(s32 a, s32 b, s32 c, s32 d);
s32 DWCUtil_HasOption(s32 a);

#pragma thumb on

extern DWCUtilSelectMethodWork sWork_util_select_method;
extern Rect16 kItemTouchRects_util_select_method[][4];

BOOL DWCUtilInput_IsTouchPressed(Rect16 *r);
void DWCUtilButtonBar_Press(s32 a);
BOOL DWCUtilInput_IsKeyPressed(s32 a);
BOOL DWCUtilInput_IsKeyRepeated(s32 a);
void DWCUtilSelectMethod_MoveCursor(s32 a);

void DWCUtilSelectMethod_HandleInput(void) {
    u32 i;

    for (i = 0; i < 4; i++) {
        if (DWCUtilInput_IsTouchPressed(&kItemTouchRects_util_select_method[DWCUtil_HasOption(1)][i])) {
            DWCUtilButtonBar_Press(1);
            sWork_util_select_method.item = i;
            DWCUtilCursor_ShowBox(kItemCursorRects_util_select_method[DWCUtil_HasOption(1)][sWork_util_select_method.item].v,
                          data_020fdcc8[DWCUtil_HasOption(1)][sWork_util_select_method.item].v,
                          data_020fdcc6[DWCUtil_HasOption(1)][sWork_util_select_method.item].v,
                          data_020fdcca[DWCUtil_HasOption(1)][sWork_util_select_method.item].v);
            return;
        }
    }
    if (DWCUtilInput_IsKeyPressed(1)) {
        DWCUtilButtonBar_Press(1);
        return;
    }
    if (DWCUtilInput_IsKeyPressed(2)) {
        DWCUtilButtonBar_Press(0);
        return;
    }
    if (DWCUtilInput_IsKeyRepeated(0x40)) {
        DWCUtilSelectMethod_MoveCursor(1);
        return;
    }
    if (DWCUtilInput_IsKeyRepeated(0x80)) {
        DWCUtilSelectMethod_MoveCursor(3);
        return;
    }
    if (DWCUtilInput_IsKeyRepeated(0x20)) {
        DWCUtilSelectMethod_MoveCursor(0);
        return;
    }
    if (DWCUtilInput_IsKeyRepeated(0x10)) {
        DWCUtilSelectMethod_MoveCursor(2);
    }
}

#pragma thumb reset
