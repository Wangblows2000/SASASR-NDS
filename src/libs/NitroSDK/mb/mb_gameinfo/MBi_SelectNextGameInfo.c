#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

extern u8 sSendBeacon_mb_gameinfo[];
u32 MBi_GetGgid(void);
u32 MBi_GetTgid(void);
void WM_SetGameInfo(u32 a, void *buf, u32 size, u32 b, u32 c, u32 d);
void MBi_InitSendStatus(void);

BOOL MBi_SelectNextGameInfo(void) {
    u8 *cur;
    if (sGameInfoList_mb_gameinfo.list == NULL) {
        WM_SetGameInfo(0, sSendBeacon_mb_gameinfo, 0x70, MBi_GetGgid(), MBi_GetTgid(), 8);
        return FALSE;
    }
    cur = sGameInfoList_mb_gameinfo.cur;
    if (cur == NULL || (cur = *(u8 **)(cur + 0x4bc)) == NULL) {
        cur = *(u8 *volatile *)&sGameInfoList_mb_gameinfo.list;
    }
    sGameInfoList_mb_gameinfo.cur = cur;
    MBi_InitSendStatus();
    sSendStatus_mb_gameinfo.f6 = sGameInfoList_mb_gameinfo.cur[0x4b4];
    sSendStatus_mb_gameinfo.state = 2;
    return TRUE;
}

#pragma thumb reset
