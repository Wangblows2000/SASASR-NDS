/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 SOCLiSocketList[];
s32 SOCLi_SocketRegisterList();

void SOCLi_SocketRegister(s32 p0) {
    SOCLi_SocketRegisterList(SOCLiSocketList, p0);
}

#pragma thumb reset
