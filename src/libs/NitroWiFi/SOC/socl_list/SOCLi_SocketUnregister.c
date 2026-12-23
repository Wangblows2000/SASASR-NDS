/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 SOCLiSocketList[];
s32 SOCLi_SocketUnregisterList();

void SOCLi_SocketUnregister(s32 p0) {
    SOCLi_SocketUnregisterList(SOCLiSocketList, p0);
}

#pragma thumb reset
