#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>

#pragma thumb on

u32 DWCi_AC_GetState(void);
s32 WCM_GetPhase(void);
u32 DWCi_AC_StartSoc(u8 *o);
u32 DWCi_AC_WaitForIpAddress(u8 *o);
u32 DWCi_AC_StartNetcheck(void);
u32 DWCi_AC_WaitForNetcheck(u8 *o);
u32 DWCi_AC_SaveConnectedAp(u8 *o);
u32 DWCi_AC_StopSoc(void);
void DWC_Netcheck_Abort(void);
void DWC_Netcheck_Destroy(void);

u32 DWCi_AC_ProcessNetwork(void) {
    u32 st = DWCi_AC_GetState();
    u8 *o = (u8 *)DWCi_AC_GetMemory(0x10);
    if (WCM_GetPhase() == 9) {
        switch (st) {
        case 10:
            st = DWCi_AC_StartSoc(o);
            break;
        case 12:
            st = DWCi_AC_WaitForIpAddress(o);
            break;
        case 13:
            st = DWCi_AC_StartNetcheck();
            break;
        case 14:
            st = DWCi_AC_WaitForNetcheck(o);
            break;
        case 15:
            st = DWCi_AC_SaveConnectedAp(o);
            break;
        case 11:
            st = DWCi_AC_StopSoc();
            break;
        }
    } else {
        switch (st) {
        case 15:
            st = DWCi_AC_SaveConnectedAp(o);
            break;
        case 11:
            st = DWCi_AC_StopSoc();
            break;
        case 14:
            DWC_Netcheck_Abort();
            DWC_Netcheck_Destroy();
        default:
            (o + o[0xd13] * 4)[0x444] = 2;
            st = 0xb;
            break;
        }
    }
    return st;
}

#pragma thumb reset
