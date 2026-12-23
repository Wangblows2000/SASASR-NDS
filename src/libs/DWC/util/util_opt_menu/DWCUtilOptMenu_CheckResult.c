#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 id;
    u8 rest[0xc];
} UnkInfo_02080688;

typedef struct {
    u8 f0;
    u8 f1;
} UnkStruct_021202c8;

extern UnkStruct_021202c8 sWork_util_opt_menu;
s32 DWCUtilButtonBar_GetPressed(void);
void DWCUtilSound_PlaySe(s32 a);
void DWCi_BM_GetWiFiInfo(UnkInfo_02080688 *info);
void DWCUtilButtonBar_SetPressed(s32 a);
void DWCUtilOptMenu_HighlightSelectedItem(void);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilOptMenu_BeginClose(void);

void DWCUtilOptMenu_CheckResult(void) {
    UnkInfo_02080688 info;
    switch (DWCUtilButtonBar_GetPressed()) {
    case 0:
        DWCUtilSound_PlaySe(7);
        break;
    case 1:
        DWCi_BM_GetWiFiInfo(&info);
        if (sWork_util_opt_menu.f0 != 0 && info.id == 0) {
            s32 n = 9;
            DWCUtilSound_PlaySe(n);
            DWCUtilButtonBar_SetPressed(n - 10);
            return;
        }
        DWCUtilSound_PlaySe(6);
        DWCUtilOptMenu_HighlightSelectedItem();
        sWork_util_opt_menu.f1 = 1;
        break;
    default:
        return;
    }
    DWCUtil_SetState(DWCUtilOptMenu_BeginClose);
}

#pragma thumb reset
