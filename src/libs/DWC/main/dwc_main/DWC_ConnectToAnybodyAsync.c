#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

BOOL DWCi_IsError(void);
void DWCi_InitConnectionList(void);
void DWCi_ChangeState(s32);
void DWCi_SetMatchType(u32);
void DWCi_ConnectToAnybodyAsync(u32, u8, u32, void *, u32, u32, u32, u32, u32, u32, u32, u32);
void DWCi_MatchedCallback(void);

BOOL DWC_ConnectToAnybodyAsync(u32 a0, s32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3, u32 s4, u32 s5, u32 s6, u32 s7) {
    if (DWCi_IsError() || sWork_dwc_main.p->state != 3) {
        return FALSE;
    }
    DWCi_InitConnectionList();
    sWork_dwc_main.p->unk80 = a3;
    sWork_dwc_main.p->unk84 = s0;
    DWCi_ChangeState(4);
    DWCi_SetMatchType(0);
    DWCi_ConnectToAnybodyAsync(a0, a1 - 1, a2, DWCi_MatchedCallback, 0, s1, s2, s3, s4, s5, s6, s7);
    return TRUE;
}

#pragma thumb reset
