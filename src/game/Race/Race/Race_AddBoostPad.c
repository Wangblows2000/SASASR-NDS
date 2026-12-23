/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void Race_AddBoostPad(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x64);
    *(u32 *)((u8 *)p0 + 0x64) = (*(u32 *)((u8 *)p0 + 0x64) + 0x1);
    *(u32 *)((u8 *)((s32)p0 + (t0 << 2)) + 0x68) = p1;
}

#pragma thumb reset
