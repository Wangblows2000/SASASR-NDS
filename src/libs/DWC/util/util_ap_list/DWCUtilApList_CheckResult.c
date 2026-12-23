#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x28];
    u8 f28;
    u8 pad29;
} UnkEntry_020823b4;

typedef struct {
    UnkEntry_020823b4 *entries; /* 0x00 */
    u8 pad4[0x34];
    void *f38;                  /* 0x38 */
    u8 pad3c[0x16];
    u8 f52;                     /* 0x52 */
    u8 f53;
    u8 f54;                     /* 0x54 */
    u8 pad55[2];
    u8 f57;                     /* 0x57 */
} UnkObj_021202f8;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    UnkObj_021202f8 *obj;
} UnkStruct_021202f8;

extern UnkStruct_021202f8 sState_util_ap_list;
s32 DWCUtilButtonBar_GetPressed(void);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtilApList_HighlightSearchButton(void);
s32 FX_DivS32(s32 a, s32 b);
void DWCUtilScrollBar_Disable(void);
void DWCUtilButtonBar_DisableInput(void);
void DWCUtilMessageBox_Open(s32 a, s32 b, s32 c, s32 d, s32 e);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilApList_WaitMessageResult(void);
void DWCUtilApList_BeginClose(void);

void DWCUtilApList_CheckResult(void) {
    s32 idx;
    if (sState_util_ap_list.obj->f38 != NULL || sState_util_ap_list.obj->f57 != 0) {
        return;
    }
    switch (DWCUtilButtonBar_GetPressed()) {
    case 0:
        DWCUtilSound_PlaySe(7);
        break;
    case 1:
        if (sState_util_ap_list.f0 == 4) {
            sState_util_ap_list.obj->f54 = 1;
            DWCUtilSound_PlaySe(6);
            DWCUtilApList_HighlightSearchButton();
            break;
        }
        idx = sState_util_ap_list.f0 + FX_DivS32(sState_util_ap_list.f2, 0x1c);
        if (sState_util_ap_list.obj->entries[idx].f28 == 2) {
            DWCUtilSound_PlaySe(9);
            DWCUtilScrollBar_Disable();
            DWCUtilButtonBar_DisableInput();
            DWCUtilMessageBox_Open(0xe, 1, 1, -1, 0);
            DWCUtil_SetState(DWCUtilApList_WaitMessageResult);
            return;
        }
        sState_util_ap_list.obj->f54 = 1;
        sState_util_ap_list.obj->f52 = idx;
        DWCUtilSound_PlaySe(6);
        break;
    default:
        return;
    }
    DWCUtil_SetState(DWCUtilApList_BeginClose);
}

#pragma thumb reset
