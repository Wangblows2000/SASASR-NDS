// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_SendMessage();
extern u8 sAossMessageQueue[];

void AOSS_OnWcmMessage(s32 p0) {
    OS_SendMessage(sAossMessageQueue, p0, 0);
}

#pragma thumb reset
