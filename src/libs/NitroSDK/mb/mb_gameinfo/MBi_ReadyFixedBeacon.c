/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sSendStatus_mb_gameinfo[];
extern u8 sGameInfoList_mb_gameinfo[];

void MBi_ReadyFixedBeacon(void) {
    if (*(u8 *)((u8 *)sSendStatus_mb_gameinfo + 0x4) == 2) {
        s32 t0 = *(u32 *)((u8 *)sGameInfoList_mb_gameinfo + 0x1c);
        if (*(u8 *)((u8 *)*(u32 *)((u8 *)sGameInfoList_mb_gameinfo + 0x1c) + 0x4b2) == 0) {
            *(u8 *)((u8 *)sSendStatus_mb_gameinfo + 0x8) = 9;
            *(u32 *)((u8 *)sGameInfoList_mb_gameinfo + 0x20) = t0;
        } else {
            *(u8 *)((u8 *)sSendStatus_mb_gameinfo + 0x8) = 4;
            *(u32 *)((u8 *)sGameInfoList_mb_gameinfo + 0x20) = (t0 + 0x220);
        }
        *(u8 *)((u8 *)sSendStatus_mb_gameinfo + 0x4) = 3;
    }
}

#pragma thumb reset
