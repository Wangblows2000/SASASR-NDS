/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gWfsPacketReceived[];

s32 WfsShare_ctor(u8 *p0, s32 p1) {
    *(u32 *)p0 = p1;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u8 *)((u8 *)p0 + 0x14) = 0;
    *(u8 *)((u8 *)p0 + 0x15) = 0;
    *(u8 *)((u8 *)p0 + 0x16) = 0;
    *(u32 *)((u8 *)p0 + 0x18) = 0;
    *(u8 *)gWfsPacketReceived = 0;
    return (s32)p0;
}

#pragma thumb reset
