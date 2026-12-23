/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 SOCLiSocketListTrash[];
s32 SOCLi_SocketGetNextPtr();

s32 SOCL_SocketIsInTrash(s32 p0) {
    s32 t0 = SOCLi_SocketGetNextPtr(SOCLiSocketListTrash, p0);
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
