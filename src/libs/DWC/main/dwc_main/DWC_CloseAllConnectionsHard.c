#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u8 pad4[0x12];
    u8 unk16;
} UnkEnt_020916c4;

extern void *sConnections_dwc_main[32];
BOOL DWCi_CancelMatching(void);
BOOL DWCi_IsError(void);
s32 DWCi_NodeInfoList_GetCount(void);
void DWCi_SetMatchGPStatus(u32);
void DWCi_FreeNatNegotiation(void);
void DWCi_ChangeState(s32);
void DWCi_ClearHostedGroup(void);
void DWCi_NodeInfoList_Clear(void);
void DWCi_SetMatchStatus(u32);
void DWCi_CloseMatching(void);
void gt2CloseAllConnectionsHard(u32);
UnkEnt_020916c4 *DWCi_NodeInfoList_GetByIndex(s32);
void DWCi_ProcessConnectionClosed(u32, u32, u32, u8);
s32 DWC_GetState(void);

s32 DWC_CloseAllConnectionsHard(void) {
    s32 found = FALSE;
    s32 i;
    UnkCtx_02120454 *p;
    ((u8 *)sWork_dwc_main.p)[0xb05] = 1;
    if (DWCi_CancelMatching()) {
        return 1;
    }
    if (sWork_dwc_main.p == NULL || DWCi_IsError() ||
        (sWork_dwc_main.p->state != 4 && sWork_dwc_main.p->state != 5)) {
        return -1;
    }
    for (i = 0; i < 32; i++) {
        if (sConnections_dwc_main[i] != NULL) {
            found = TRUE;
            break;
        }
    }
    if (!found) {
        DWCi_NodeInfoList_GetCount();
        DWCi_SetMatchGPStatus(1);
        DWCi_FreeNatNegotiation();
        DWCi_ChangeState(3);
        DWCi_ClearHostedGroup();
        DWCi_NodeInfoList_Clear();
        DWCi_SetMatchStatus(0);
        DWCi_CloseMatching();
        return 1;
    }
    ((u8 *)sWork_dwc_main.p)[0x2d] = 1;
    gt2CloseAllConnectionsHard(sWork_dwc_main.p->unk0);
    while (DWCi_NodeInfoList_GetCount() > 1) {
        for (i = 0; i < DWCi_NodeInfoList_GetCount(); i++) {
            UnkEnt_020916c4 *e = DWCi_NodeInfoList_GetByIndex(i);
            if (e->unk0 != sWork_dwc_main.p->unk64) {
                DWCi_ProcessConnectionClosed(0, 0, 1, e->unk16);
            }
        }
    }
    ((u8 *)sWork_dwc_main.p)[0x2d] = 0;
    DWCi_NodeInfoList_Clear();
    DWCi_SetMatchStatus(0);
    DWCi_CloseMatching();
    if (DWC_GetState() != 3) {
        DWCi_FreeNatNegotiation();
        DWCi_ChangeState(3);
        DWCi_ClearHostedGroup();
    }
    return 0;
}

#pragma thumb reset
