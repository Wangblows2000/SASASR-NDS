#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x1d];
    u8 f1d;
} UnkWork_0212032c;

typedef struct {
    u8 f0;
    u8 pad1[3];
    UnkWork_0212032c *f4;
} UnkStruct_0212032c;

typedef struct {
    u8 pad0[0xe7];
    u8 fe7;
} UnkStruct_0208897c;

extern UnkStruct_0212032c sState_util_connection;
BOOL DWCUtilFade_IsActive(s32 a);
UnkStruct_0208897c *DWCUtilConfig_GetEdited(void);
void DWCUtilButtonBar_Close(void);
void DWCUtilFade_Start(s32 a, s32 b, s32 c, s32 d);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilConnection_WaitFadeOut(void);

void DWCUtilConnection_StartFadeOut(void) {
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    if (sState_util_connection.f4->f1d == 1) {
        if (sState_util_connection.f0 == 3 || DWCUtilConfig_GetEdited()->fe7 != 0xff) {
            DWCUtilButtonBar_Close();
        }
    }
    DWCUtilFade_Start(3, 1, 1, 8);
    DWCUtilFade_Start(3, 0, 0x14, 8);
    DWCUtil_SetState(DWCUtilConnection_WaitFadeOut);
}

#pragma thumb reset
