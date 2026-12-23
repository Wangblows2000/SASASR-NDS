#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

void MBi_InitSendStatus(void);

void MB_InitSendGameInfoStatus(void) {
    sGameInfoList_mb_gameinfo.list = NULL;
    sGameInfoList_mb_gameinfo.cur = NULL;
    sSendStatus_mb_gameinfo.state = 1;
    sGameInfoList_mb_gameinfo.f14 = 0;
    MBi_InitSendStatus();
}

#pragma thumb reset
