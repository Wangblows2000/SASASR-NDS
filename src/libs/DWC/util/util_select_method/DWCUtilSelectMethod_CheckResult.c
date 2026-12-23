#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s8 f0;
    s8 f1;
    u8 f2;
    u8 f3;
    void *f4;
} UnkStruct_02120334;

extern UnkStruct_02120334 sWork_util_select_method;
s32 DWCUtilButtonBar_GetPressed(void);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtilSelectMethod_HighlightSelection(void);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilSelectMethod_BeginClose(void);

void DWCUtilSelectMethod_CheckResult(void) {
    switch (DWCUtilButtonBar_GetPressed()) {
    case 0:
        DWCUtilSound_PlaySe(7);
        break;
    case 1:
        DWCUtilSound_PlaySe(6);
        DWCUtilSelectMethod_HighlightSelection();
        sWork_util_select_method.f2 = 1;
        break;
    default:
        return;
    }
    DWCUtil_SetState(DWCUtilSelectMethod_BeginClose);
}

#pragma thumb reset
