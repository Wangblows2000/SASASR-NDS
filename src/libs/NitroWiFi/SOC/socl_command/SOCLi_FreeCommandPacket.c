/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 SOCLiCommandPacketQueue[];
s32 OS_SendMessage();

void SOCLi_FreeCommandPacket(s32 p0) {
    if ((s32)p0 != 0) {
        OS_SendMessage(SOCLiCommandPacketQueue, p0, 0);
    }
}

#pragma thumb reset
