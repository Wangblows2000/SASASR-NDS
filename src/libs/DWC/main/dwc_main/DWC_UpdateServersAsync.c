#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

BOOL DWCi_IsError(void);
BOOL DWCi_IsUpdatingServers(void);
void DWCi_UpdateServersAsync(void *, void *, void *, u32, u32, u32, u32, u32);
void DWCi_UpdateServersCallback(void);

BOOL DWC_UpdateServersAsync(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2) {
    if (DWCi_IsError() || sWork_dwc_main.p->state < 3 || DWCi_IsUpdatingServers()) {
        return FALSE;
    }
    sWork_dwc_main.p->unk78 = a1;
    sWork_dwc_main.p->unk7C = a2;
    DWCi_UpdateServersAsync(sWork_dwc_main.p->unkD8, sWork_dwc_main.p->unk1D8, DWCi_UpdateServersCallback, 0, a3, s0, s1, s2);
    return TRUE;
}

#pragma thumb reset
