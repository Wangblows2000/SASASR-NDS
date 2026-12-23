/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void GateList_SetPassed(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x4) = (*(u32 *)((u8 *)p0 + 0x4) + 0x1);
    *(u8 *)((u8 *)((s32)p0 + (s32)p1) + 0x198) = 1;
    *(u8 *)((u8 *)*(u32 *)((u8 *)*(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 2)) + 0x8) + 0x40) + 0x4) = 0;
}

#pragma thumb reset
