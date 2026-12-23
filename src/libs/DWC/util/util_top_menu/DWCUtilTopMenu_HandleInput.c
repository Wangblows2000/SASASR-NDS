#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 v;
    u16 pad[3];
} UnkTab_0207fa2c;

extern u8 kItemTouchRects_util_top_menu[][8];
extern u8 sWork_util_top_menu;
extern UnkTab_0207fa2c kItemCursorRects_util_top_menu[];
extern UnkTab_0207fa2c data_020fd8f6[];
extern UnkTab_0207fa2c data_020fd8f8[];
extern UnkTab_0207fa2c data_020fd8fa[];

BOOL DWCUtilInput_IsTouchPressed(void *rect);
BOOL DWCUtilInput_IsKeyPressed(s32 key);
BOOL DWCUtilInput_IsKeyRepeated(s32 key);
void DWCUtilButtonBar_Press(s32 a);
void DWCUtilCursor_ShowBox(int a, int b, int c, int d);
void DWCUtilTopMenu_MoveSelection(s32 dir);

void DWCUtilTopMenu_HandleInput(void) {
    u32 i;

    for (i = 0; i < 2; i++) {
        if (DWCUtilInput_IsTouchPressed(kItemTouchRects_util_top_menu[i])) {
            DWCUtilButtonBar_Press(1);
            sWork_util_top_menu = i;
            DWCUtilCursor_ShowBox(kItemCursorRects_util_top_menu[sWork_util_top_menu].v, data_020fd8f8[sWork_util_top_menu].v,
                          data_020fd8f6[sWork_util_top_menu].v, data_020fd8fa[sWork_util_top_menu].v);
            return;
        }
    }
    if (DWCUtilInput_IsKeyPressed(1)) {
        DWCUtilButtonBar_Press(1);
    } else if (DWCUtilInput_IsKeyPressed(2)) {
        DWCUtilButtonBar_Press(0);
    } else if (DWCUtilInput_IsKeyRepeated(0x40)) {
        DWCUtilTopMenu_MoveSelection(1);
    } else if (DWCUtilInput_IsKeyRepeated(0x80)) {
        DWCUtilTopMenu_MoveSelection(3);
    } else if (DWCUtilInput_IsKeyRepeated(0x20)) {
        DWCUtilTopMenu_MoveSelection(0);
    } else if (DWCUtilInput_IsKeyRepeated(0x10)) {
        DWCUtilTopMenu_MoveSelection(2);
    }
}

#pragma thumb reset
