// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u32 f8;
    u8 padc[0xc];
    u32 f18;
} UnkStruct_0211eca0;

extern UnkStruct_0211eca0 sAossWcm;

s32 WCM_SearchAsync(u32 a, u32 b, u32 c);
s32 WCM_DisconnectAsync(void);
s32 WCM_StartupAsync(u32 a, void (*cb)(void *));
void AOSS_WcmNotify(void *arg);

BOOL AOSS_WcmReturnToIdle(void) {
    switch (sAossWcm.f18) {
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
        if (WCM_StartupAsync(sAossWcm.f8, AOSS_WcmNotify) != 3) {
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
