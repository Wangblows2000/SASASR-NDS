#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
} UnkStruct_021202e0;

extern UnkStruct_021202e0 sWork_util_move_failed;
s32 DWCUtilButtonBar_GetPressed(void);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilMoveFailed_BeginClose(void);

void DWCUtilMoveFailed_CheckResult(void) {
    s32 n;
    switch (DWCUtilButtonBar_GetPressed()) {
    case 1:
        sWork_util_move_failed.f1 = 1;
        n = 6;
        break;
    case 0:
        sWork_util_move_failed.f1 = 0;
        n = 7;
        break;
    default:
        return;
    }
    DWCUtilSound_PlaySe(n);
    DWCUtil_SetState(DWCUtilMoveFailed_BeginClose);
}

#pragma thumb reset
