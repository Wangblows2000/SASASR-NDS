// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u32 f8;
    u8 padc[0xc];
    u8 pad1c[0x14];
    u32 f2c;
} UnkStruct_0211ecf0;

extern UnkStruct_0211ecf0 sRakuRaku;

s32 WCM_SearchAsync(u32 a, u32 b, u32 c);
s32 WCM_DisconnectAsync(void);
s32 WCM_StartupAsync(u32 a, void (*cb)(void *));
void RakuRaku_WcmNotify(void *arg);

BOOL RakuRaku_WcmReturnToIdle(void) {
    switch (sRakuRaku.f2c) {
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
        if (WCM_StartupAsync(sRakuRaku.f8, RakuRaku_WcmNotify) != 3) {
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
