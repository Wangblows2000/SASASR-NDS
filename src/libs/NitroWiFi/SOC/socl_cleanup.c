#include <nitro/types.h>
#include "libs/NitroWiFi/SOC/socl_cleanup.h"
#include "libs/DWC/auth/dwc_http.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroWiFi/CPS/network.h"
#include "libs/NitroWiFi/SOC/socl_close.h"
#include "libs/NitroWiFi/SOC/socl_command.h"
#include "libs/NitroWiFi/SOC/socl_create.h"
#include "libs/NitroWiFi/SOC/socl_misc.h"
#include "libs/NitroWiFi/WCM/wcm_cpsif.h"

typedef struct UnkStruct_021136cc_SOCL_Cleanup UnkStruct_021136cc_SOCL_Cleanup;

struct UnkStruct_021136cc_SOCL_Cleanup {
    u8 pad[0x1c];
    void (*free)(void *p);
    u8 pad2[8];
    s32 f28;
};

#pragma thumb on

s32 SOCL_Cleanup(void) {
    s32 r;

    if (SOCLiRequestedIP == NULL) {
        SOCLiRequestedIP = (void *)CPSMyIp;
    }
    r = SOCL_CalmDown();
    while (r == -26) {
        OS_Sleep(100);
        r = SOCL_CalmDown();
    }
    r = SOCLi_CleanupCommandPacketQueue();
    if (r >= 0) {
        SOCLi_CleanupCPS();
        if ((*(UnkStruct_021136cc_SOCL_Cleanup * *)&SOCLiConfigPtr)->f28 == 0) {
            (*(UnkStruct_021136cc_SOCL_Cleanup * *)&SOCLiConfigPtr)->free(SOCLiCPSConfig.buf);
        }
        (*(UnkStruct_021136cc_SOCL_Cleanup * *)&SOCLiConfigPtr) = NULL;
        SOCLi_InitSocketCount();
    }
    return r;
}

void SOCLi_CleanupCPS(void) {
    CPS_Cleanup();
    CPS_SetScavengerCallback(0);
    CPS_SetAddressCheckCallback(0);
    WCM_SetRecvDCFCallback(0);
}

s32 SOCL_CloseAll(void) {
    UnkStruct_Sock_SOCL_CloseAll *s;
    u32 e;

    for (;;) {
        e = OS_DisableInterrupts();
        for (s = (*(UnkStruct_Sock_SOCL_CloseAll * *)SOCLiSocketList); s != NULL; s = s->next) {
            if (s != SOCLiUDPSendSocket && !(s->flags & 0x10)) {
                break;
            }
        }
        OS_RestoreInterrupts(e);
        if (s == NULL) {
            break;
        }
        SOCL_Close((int)s);
    }
    s = (*(UnkStruct_Sock_SOCL_CloseAll * *)SOCLiSocketList);
    if (s == NULL || (s == SOCLiUDPSendSocket && s->next == NULL)) {
        if ((*(void * *)SOCLiSocketListTrash) == NULL) {
            return 0;
        }
    }
    return -26;
}

s32 SOCL_CalmDown(void) {
    s32 r;

    if (SOCLiUDPSendSocket != NULL) {
        r = SOCL_CloseAll();
        if (r == 0) {
            SOCL_Close((int)SOCLiUDPSendSocket);
            if (SOCL_IsClosed((s32)SOCLiUDPSendSocket)) {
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

