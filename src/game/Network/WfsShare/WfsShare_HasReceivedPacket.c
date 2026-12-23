/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gWfsPacketReceived[];

s32 WfsShare_HasReceivedPacket(void) {
    return *(u8 *)gWfsPacketReceived;
}

#pragma thumb reset
