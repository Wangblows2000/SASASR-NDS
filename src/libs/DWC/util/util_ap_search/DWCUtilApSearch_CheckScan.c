#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
} UnkStruct_02120328;

typedef struct {
    u8 pad0[0x28];
    u8 f28;
    u8 pad29;
} UnkEntry_020862b8;

extern UnkStruct_02120328 sState_util_ap_search;
void DWCUtilSound_StopSe(void);
s32 DWCUtilApScan_GetResults(UnkEntry_020862b8 **out);
void DWCUtilMessageBox_Open(s32 a, s32 b, s32 c, s32 d, s32 e);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtilButtonBar_DisableInput(void);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilApSearch_WaitMessageResult(void);
void DWCUtilApSearch_BeginClose(void);

void DWCUtilApSearch_CheckScan(void) {
    UnkEntry_020862b8 *list;
    s32 n;
    s32 i;
    sState_util_ap_search.f2++;
    if (sState_util_ap_search.f2 < 300) {
        return;
    }
    DWCUtilSound_StopSe();
    n = DWCUtilApScan_GetResults(&list);
    if (n == 0) {
        sState_util_ap_search.f0 = 2;
        DWCUtilMessageBox_Open(0xf, 1, 1, -1, 0);
        DWCUtilSound_PlaySe(0x12);
        DWCUtilButtonBar_DisableInput();
        DWCUtil_SetState(DWCUtilApSearch_WaitMessageResult);
        return;
    }
    for (i = 0; i < n; i++) {
        if (list[i].f28 != 2) {
            break;
        }
    }
    if (i == n) {
        sState_util_ap_search.f0 = 3;
        DWCUtilMessageBox_Open(0xe, 1, 1, -1, 0);
        DWCUtilSound_PlaySe(0x12);
        DWCUtilButtonBar_DisableInput();
        DWCUtil_SetState(DWCUtilApSearch_WaitMessageResult);
        return;
    }
    sState_util_ap_search.f0 = 1;
    DWCUtilSound_PlaySe(0xf);
    DWCUtil_SetState(DWCUtilApSearch_BeginClose);
}

#pragma thumb reset
