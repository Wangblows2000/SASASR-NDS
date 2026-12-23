/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MIi_CpuCopy16();

void NetSession_SetLocalName(s32 p0, s32 p1) {
    MIi_CpuCopy16(p1, ((u8 *)p0 + 0x58), 0x18);
    *(u16 *)((u8 *)p0 + 0x6e) = 0;
}

#pragma thumb reset
