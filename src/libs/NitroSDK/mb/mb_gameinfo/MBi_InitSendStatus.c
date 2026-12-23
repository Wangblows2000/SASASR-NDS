/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sSendStatus_mb_gameinfo[];

void MBi_InitSendStatus(void) {
    *(u8 *)((u8 *)sSendStatus_mb_gameinfo + 0x5) = 0;
    *(u8 *)((u8 *)sSendStatus_mb_gameinfo + 0x6) = 0;
    *(u8 *)((u8 *)sSendStatus_mb_gameinfo + 0x7) = 0;
    *(u8 *)((u8 *)sSendStatus_mb_gameinfo + 0x8) = 0;
    *(u8 *)((u8 *)sSendStatus_mb_gameinfo + 0x9) = 0;
}

#pragma thumb reset
