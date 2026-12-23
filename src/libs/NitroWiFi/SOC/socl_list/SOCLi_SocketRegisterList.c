/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void SOCLi_SocketRegisterList(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p1 + 0xb8) = *(u32 *)p0;
    *(u32 *)p0 = p1;
}

#pragma thumb reset
