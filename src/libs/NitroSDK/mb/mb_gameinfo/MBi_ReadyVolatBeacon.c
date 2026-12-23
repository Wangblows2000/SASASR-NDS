/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sGameInfoList_mb_gameinfo[];
extern u8 sSendStatus_mb_gameinfo[];

void MBi_ReadyVolatBeacon(void) {
    *(u16 *)((u8 *)*(u32 *)((u8 *)sGameInfoList_mb_gameinfo + 0x1c) + 0x4b0) = 1;
    *(u8 *)((u8 *)sSendStatus_mb_gameinfo + 0x6) = *(u8 *)((u8 *)*(u32 *)((u8 *)sGameInfoList_mb_gameinfo + 0x1c) + 0x4b4);
    *(u8 *)((u8 *)sSendStatus_mb_gameinfo + 0x4) = 5;
}

#pragma thumb reset
