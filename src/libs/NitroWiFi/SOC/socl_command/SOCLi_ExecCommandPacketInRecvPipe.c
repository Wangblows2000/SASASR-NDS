/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SOCLi_ExecCommandPacket();

void SOCLi_ExecCommandPacketInRecvPipe(s32 p0) {
    SOCLi_ExecCommandPacket(*(u32 *)((u8 *)p0 + 0xa0));
}

#pragma thumb reset
