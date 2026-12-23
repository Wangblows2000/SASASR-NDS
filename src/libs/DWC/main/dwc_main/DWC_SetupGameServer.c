#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

BOOL DWCi_IsError(void);
void DWCi_InitConnectionList(void);
void DWCi_ChangeState(s32);
void DWCi_SetMatchType(u32);
void DWCi_SetupGameServer(u32, u8, void *, u32, u32, u32, u32, u32, u32);
void DWCi_MatchedCallback(void);

BOOL DWC_SetupGameServer(u32 a0, s32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3, u32 s4) {
    if (DWCi_IsError() || sWork_dwc_main.p->state != 3) {
        return FALSE;
    }
    DWCi_InitConnectionList();
    sWork_dwc_main.p->unk80 = a2;
    sWork_dwc_main.p->unk84 = a3;
    DWCi_ChangeState(4);
    DWCi_SetMatchType(2);
    DWCi_SetupGameServer(a0, a1 - 1, DWCi_MatchedCallback, 0, s0, s1, s2, s3, s4);
    return TRUE;
}

#pragma thumb reset
