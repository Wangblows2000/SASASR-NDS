#include <nitro/types.h>
#include "w63/ctx450.h"

#pragma thumb on

BOOL DWCi_Acc_IsAuthentic(UnkSub_w63_02120450 *s);
void DWCi_Acc_LoginIdToUserName(void *id, u32 a, char *out);
u64 DWCi_Acc_GetUserId(void *p);
BOOL DWCi_Acc_IsValidLoginId(UnkId_w63 *id);
BOOL DWCi_Acc_CheckConsoleUserId(UnkId_w63 *id);
void DWCi_Acc_CreateTempLoginId(UnkId_w63 *id);
u64 OS_GetTick(void);
void DWCi_Acc_SetPlayerId(UnkId_w63 *id, u32 v);
void DWCi_NasLogin_StartAsync(u32 a, char *s, u64 v, void *fn1, void *fn2);
void *DWC_Alloc(u32 heap, u32 size);
void DWC_Free(u32 heap, void *p, u32 a);

void DWCi_RemoteLogin(void) {
    u64 v;

    if (DWCi_Acc_IsAuthentic(spLoginControl_dwc_login->f1c)) {
        DWCi_Acc_LoginIdToUserName(spLoginControl_dwc_login->f1c->f10, spLoginControl_dwc_login->f1c->f24, spLoginControl_dwc_login->f248);
        v = DWCi_Acc_GetUserId(spLoginControl_dwc_login->f1c->f10);
    } else {
        if (!DWCi_Acc_IsValidLoginId(&spLoginControl_dwc_login->f3c)) {
            if (DWCi_Acc_CheckConsoleUserId(&spLoginControl_dwc_login->f1c->f4)) {
                spLoginControl_dwc_login->f3c = spLoginControl_dwc_login->f1c->f4;
            } else {
                DWCi_Acc_CreateTempLoginId(&spLoginControl_dwc_login->f3c);
            }
        } else {
            DWCi_Acc_SetPlayerId(&spLoginControl_dwc_login->f3c, (u32)((OS_GetTick() * 0x5d588b656c078965ULL + 0x269ec3) >> 32));
        }
        DWCi_Acc_LoginIdToUserName(&spLoginControl_dwc_login->f3c, spLoginControl_dwc_login->fc, spLoginControl_dwc_login->f248);
        v = 0;
    }
    DWCi_NasLogin_StartAsync(spLoginControl_dwc_login->f10, spLoginControl_dwc_login->f251, v, DWC_Alloc, DWC_Free);
}

#pragma thumb reset
