#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 v;
    u16 pad[3];
} UnkEntry_020fd93c;

typedef struct {
    u32 a;
    u32 b;
} UnkRect_020fd924;

typedef struct {
    u8 f0;
    u8 f1;
} UnkStruct_021202c8;

extern UnkStruct_021202c8 sWork_util_opt_menu;
extern UnkRect_020fd924 kItemTouchRects_util_opt_menu[];
extern UnkEntry_020fd93c kItemCursorRects_util_opt_menu[];
extern UnkEntry_020fd93c data_020fd93e[];
extern UnkEntry_020fd93c data_020fd940[];
extern UnkEntry_020fd93c data_020fd942[];
BOOL DWCUtilInput_IsTouchPressed(UnkRect_020fd924 *r);
void DWCUtilButtonBar_Press(s32 a);
void DWCUtilCursor_ShowBox(u16 a, u16 b, u16 c, u16 d);
BOOL DWCUtilInput_IsKeyPressed(s32 a);
BOOL DWCUtilInput_IsKeyRepeated(s32 a);
void DWCUtilOptMenu_MoveSelection(s32 a);

void DWCUtilOptMenu_HandleInput(void) {
    u32 i;
    for (i = 0; i < 3; i++) {
        if (DWCUtilInput_IsTouchPressed(&kItemTouchRects_util_opt_menu[i])) {
            DWCUtilButtonBar_Press(1);
            sWork_util_opt_menu.f0 = i;
            DWCUtilCursor_ShowBox(kItemCursorRects_util_opt_menu[sWork_util_opt_menu.f0].v, data_020fd940[sWork_util_opt_menu.f0].v,
                          data_020fd93e[sWork_util_opt_menu.f0].v, data_020fd942[sWork_util_opt_menu.f0].v);
            return;
        }
    }
    if (DWCUtilInput_IsKeyPressed(1)) {
        DWCUtilButtonBar_Press(1);
    } else if (DWCUtilInput_IsKeyPressed(2)) {
        DWCUtilButtonBar_Press(0);
    } else if (DWCUtilInput_IsKeyRepeated(0x40)) {
        DWCUtilOptMenu_MoveSelection(1);
    } else if (DWCUtilInput_IsKeyRepeated(0x80)) {
        DWCUtilOptMenu_MoveSelection(3);
    }
}

#pragma thumb reset
