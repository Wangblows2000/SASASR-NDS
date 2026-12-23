#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 v[8];
} UnkRect_020fdbb0;

typedef struct {
    u8 f0;
} UnkStruct_0212032c;

extern UnkStruct_0212032c sState_util_connection;
extern UnkRect_020fdbb0 kItemRects_util_connection[];
BOOL DWCUtilInput_IsTouchPressed(UnkRect_020fdbb0 *r);
void DWCUtilButtonBar_Press(s32 a);
void DWCUtilConnection_UpdateCursor(void);
BOOL DWCUtilInput_IsKeyPressed(s32 a);
BOOL DWCUtilInput_IsKeyRepeated(s32 a);
void DWCUtilConnection_MoveCursor(s32 a);

void DWCUtilConnection_HandleInput(void) {
    u32 i;
    for (i = 0; i < 7; i++) {
        if (DWCUtilInput_IsTouchPressed(&kItemRects_util_connection[i])) {
            DWCUtilButtonBar_Press(1);
            sState_util_connection.f0 = i;
            DWCUtilConnection_UpdateCursor();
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
        DWCUtilConnection_MoveCursor(1);
        return;
    }
    if (DWCUtilInput_IsKeyRepeated(0x80)) {
        DWCUtilConnection_MoveCursor(3);
        return;
    }
    if (DWCUtilInput_IsKeyRepeated(0x20)) {
        DWCUtilConnection_MoveCursor(0);
        return;
    }
    if (DWCUtilInput_IsKeyRepeated(0x10)) {
        DWCUtilConnection_MoveCursor(2);
    }
}

#pragma thumb reset
