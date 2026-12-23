/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 closesocket();
s32 TableFree();
s32 ArrayFree();
s32 gsifree();
s32 SocketShutDown();

void gti2CloseSocket(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x1c) != 0) {
        *(u32 *)((u8 *)p0 + 0x14) = 1;
        return;
    }
    closesocket(*(u32 *)p0);
    TableFree(*(u32 *)((u8 *)p0 + 0xc));
    ArrayFree(*(u32 *)((u8 *)p0 + 0x10));
    gsifree(p0);
    SocketShutDown();
}

#pragma thumb reset
