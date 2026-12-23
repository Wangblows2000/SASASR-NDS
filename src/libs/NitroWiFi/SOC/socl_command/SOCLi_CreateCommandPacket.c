/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SOCLi_AllocCommandPacket();

void SOCLi_CreateCommandPacket(s32 p0, s32 p1, s32 p2) {
    s32 t0 = SOCLi_AllocCommandPacket(p2);
    if (t0 != 0) {
        *(u32 *)t0 = p0;
        *(u32 *)((u8 *)t0 + 0x4) = p1;
        *(u32 *)((u8 *)t0 + 0x8) = 0;
        *(u8 *)((u8 *)t0 + 0xc) = *(s8 *)((u8 *)p1 + 0xaf);
        *(u8 *)((u8 *)t0 + 0xd) = p2;
    }
}

#pragma thumb reset
