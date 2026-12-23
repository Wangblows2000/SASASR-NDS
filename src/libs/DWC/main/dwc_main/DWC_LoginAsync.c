#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

BOOL DWCi_IsError(void);
void MIi_CpuClear16(u32, void *, u32);
u32 DWCi_WStrLen(const u16 *);
void MIi_CpuCopy16(const void *, void *, u32);
s32 DWC_GetInetStatus(void);
void DWCi_StopLogin(s32, s32);
void DWCi_ChangeState(s32);
void GSIStartAvailableCheck(u32);

BOOL DWC_LoginAsync(const u16 *name, u32 a1, u32 a2, u32 a3) {
    u32 len;
    if (name == 0) {
        return FALSE;
    }
    if (DWCi_IsError() || sWork_dwc_main.p->state != 0) {
        return FALSE;
    }
    sWork_dwc_main.p->unk70 = a2;
    sWork_dwc_main.p->unk74 = a3;
    if (name == 0 || name[0] == 0) {
        len = 0;
    } else {
        MIi_CpuClear16(0, sWork_dwc_main.p->name, 0x34);
        if (DWCi_WStrLen(name) <= 25) {
            len = DWCi_WStrLen(name);
        } else {
            len = 25;
        }
        MIi_CpuCopy16(name, sWork_dwc_main.p->name, len * 2);
    }
    sWork_dwc_main.p->name[len] = 0;
    if (DWC_GetInetStatus() != 4) {
        DWCi_StopLogin(2, 0xffff1596);
        return FALSE;
    }
    DWCi_ChangeState(1);
    GSIStartAvailableCheck(sWork_dwc_main.p->unk68);
    return TRUE;
}

#pragma thumb reset
