#include <nitro/types.h>

#pragma thumb on

void DWC_ProcessInet(void);
BOOL DWCi_IsInetDisconnected(void);
u8 DWC_AC_GetApType(void);
s32 WCM_GetPhase(void);
void DWCi_SetError(s32 a, s32 b);

BOOL DWC_UpdateConnection(void) {
    u8 v;
    DWC_ProcessInet();
    if (DWCi_IsInetDisconnected()) {
        v = DWC_AC_GetApType();
    if (v == 0xff || v > 0x63) {
        v = 0x63;
    }
    if (WCM_GetPhase() == 0xb) {
        DWCi_SetError(9, -0xd674 - v);
    } else {
        DWCi_SetError(8, -0xd2f0 - v);
    }
    return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
