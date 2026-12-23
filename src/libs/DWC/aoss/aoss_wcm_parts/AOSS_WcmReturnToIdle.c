// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss_wcm.h"
#include "libs/NitroWiFi/WCM/wcm_system.h"

typedef struct UnkStruct_0211eca0_AOSS_WcmReturnToIdle UnkStruct_0211eca0_AOSS_WcmReturnToIdle;

struct UnkStruct_0211eca0_AOSS_WcmReturnToIdle {
    u8 pad0[8];
    u32 f8;
    u8 padc[0xc];
    u32 f18;
};

#pragma thumb on

BOOL AOSS_WcmReturnToIdle(void) {
    switch ((*(UnkStruct_0211eca0_AOSS_WcmReturnToIdle *)&sAossWcm).f18) {
    case 5:
        if (WCM_SearchAsync(0, 0, 0) != 3) {
            return FALSE;
        }
        break;
    case 7:
        if (WCM_DisconnectAsync() != 3) {
            return FALSE;
        }
        break;
    case 1:
        if (WCM_StartupAsync((void *)(*(UnkStruct_0211eca0_AOSS_WcmReturnToIdle *)&sAossWcm).f8, ((void (*)(void *))AOSS_WcmNotify)) != 3) {
            return FALSE;
        }
        break;
    case 0:
    case 2:
    case 3:
    case 4:
    case 6:
    case 8:
    default:
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
