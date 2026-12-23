#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x1d];
    u8 f1d;
} UnkWork_020867ac;

typedef struct {
    u8 f0;
    u8 pad1[3];
    UnkWork_020867ac *f4;
} UnkStruct_020867ac;

extern UnkStruct_020867ac sState_util_connection;
extern const s8 kEraseDigitPos_util_connection[];

s32 DWCUtilButtonBar_GetPressed(void);
s32 DWCUtil_GetStartMenu(void);
void DWCUtilSound_PlaySe(s32 se);
void DWCUtilButtonBar_DisableInput(void);
void DWCUtilExit_StartFadeOut(void);
s32 DWCUtilConfig_GetStatus(s32 a);
void DWCUtilButtonBar_SetPressed(s32 a);
s32 DWCUtil_GetLanguage(void);
void DWCUtilMessageBox_Open(s32 a, s32 b, s32 c, s32 d, s32 e);
void DWCUtilConnection_ShowErasePressed(void);
void DWCUtilConnection_WaitEraseResult(void);
void DWCUtilConfig_BeginEdit(void);
void DWCUtilConnection_HighlightSelection(void);
void DWCUtilConnection_BeginClose(void);

void DWCUtilConnection_CheckResult(void) {
    s32 idx;
    s32 k;

    switch (DWCUtilButtonBar_GetPressed()) {
    case 0:
        switch (DWCUtil_GetStartMenu()) {
        case 0:
            DWCUtilSound_PlaySe(7);
            sState_util_connection.f4->f1d = 2;
            break;
        case 1:
            DWCUtilButtonBar_DisableInput();
            DWCUtil_SetState(DWCUtilExit_StartFadeOut);
            return;
        }
        break;
    case 1:
        sState_util_connection.f4->f1d = 1;
        if (sState_util_connection.f0 >= 4) {
            idx = sState_util_connection.f0 - 4;
            if (DWCUtilConfig_GetStatus(idx) == 0xff) {
                DWCUtilSound_PlaySe(9);
                DWCUtilButtonBar_SetPressed(-1);
                return;
            }
            DWCUtilSound_PlaySe(6);
            k = DWCUtil_GetLanguage();
            DWCUtilMessageBox_Open(0x46, 0, 1, kEraseDigitPos_util_connection[k], idx + 1);
            DWCUtilConnection_ShowErasePressed();
            DWCUtilButtonBar_DisableInput();
            DWCUtil_SetState(DWCUtilConnection_WaitEraseResult);
            return;
        }
        if (sState_util_connection.f0 <= 2) {
            DWCUtilConfig_BeginEdit();
        }
        DWCUtilSound_PlaySe(6);
        DWCUtilConnection_HighlightSelection();
        break;
    default:
        return;
    }
    DWCUtil_SetState(DWCUtilConnection_BeginClose);
}

#pragma thumb reset
