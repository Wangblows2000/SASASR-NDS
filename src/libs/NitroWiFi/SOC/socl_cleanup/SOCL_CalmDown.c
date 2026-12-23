#include <nitro/types.h>

extern void *SOCLiUDPSendSocket;
s32 SOCL_CloseAll(void);
void SOCL_Close(void *s);
BOOL SOCL_IsClosed(void *s);
void SOCLi_TrashSocket(void);
s32 CPS_CalmDown(void);
void WCM_SetRecvDCFCallback(s32 a);

#pragma thumb on

s32 SOCL_CalmDown(void) {
    s32 r;

    if (SOCLiUDPSendSocket != NULL) {
        r = SOCL_CloseAll();
        if (r == 0) {
            SOCL_Close(SOCLiUDPSendSocket);
            if (SOCL_IsClosed(SOCLiUDPSendSocket)) {
                SOCLiUDPSendSocket = NULL;
            }
            r = -26;
        }
        SOCLi_TrashSocket();
    } else if (CPS_CalmDown()) {
        r = 0;
        WCM_SetRecvDCFCallback(0);
    } else {
        r = -26;
    }
    return r;
}

#pragma thumb reset
