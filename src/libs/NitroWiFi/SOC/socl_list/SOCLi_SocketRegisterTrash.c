/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 SOCLiSocketListTrash[];
s32 SOCLi_SocketRegisterList();

void SOCLi_SocketRegisterTrash(s32 p0) {
    SOCLi_SocketRegisterList(SOCLiSocketListTrash, p0);
}

#pragma thumb reset
