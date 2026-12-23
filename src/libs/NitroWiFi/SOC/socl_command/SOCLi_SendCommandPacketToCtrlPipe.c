/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SOCLi_GetCtrlPipe();
s32 SOCLi_SendCommandPacket();

void SOCLi_SendCommandPacketToCtrlPipe(s32 p0, s32 p1) {
    s32 t0 = SOCLi_GetCtrlPipe();
    SOCLi_SendCommandPacket(t0, p1);
}

#pragma thumb reset
