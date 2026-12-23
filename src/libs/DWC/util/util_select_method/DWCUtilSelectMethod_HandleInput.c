#include <nitro/types.h>
#include <w62/w62.h>
#include <w62/rect.h>

#pragma thumb on

typedef struct {
    s8 f0;
    s8 f1;
    u8 f2;
    u8 f3;
    void *f4;
} UnkStruct_02086f14;

typedef struct {
    u8 v[8];
} UnkHit_02086f14;

extern UnkStruct_02086f14 sWork_util_select_method;
extern UnkHit_02086f14 kItemTouchRects_util_select_method[][4];

BOOL DWCUtilInput_IsTouchPressed(UnkHit_02086f14 *r);
void DWCUtilButtonBar_Press(s32 a);
BOOL DWCUtilInput_IsKeyPressed(s32 a);
BOOL DWCUtilInput_IsKeyRepeated(s32 a);
void DWCUtilSelectMethod_MoveCursor(s32 a);

void DWCUtilSelectMethod_HandleInput(void) {
    u32 i;

    for (i = 0; i < 4; i++) {
        if (DWCUtilInput_IsTouchPressed(&kItemTouchRects_util_select_method[DWCUtil_HasOption(1)][i])) {
            DWCUtilButtonBar_Press(1);
            sWork_util_select_method.f1 = i;
            DWCUtilCursor_ShowBox(kItemCursorRects_util_select_method[DWCUtil_HasOption(1)][sWork_util_select_method.f1].v,
                          data_020fdcc8[DWCUtil_HasOption(1)][sWork_util_select_method.f1].v,
                          data_020fdcc6[DWCUtil_HasOption(1)][sWork_util_select_method.f1].v,
                          data_020fdcca[DWCUtil_HasOption(1)][sWork_util_select_method.f1].v);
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
