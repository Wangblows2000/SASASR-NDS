/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void gti2BufferWriteUShort(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    *(u32 *)((u8 *)p0 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) + 0x1);
    *(u8 *)((u8 *)*(u32 *)p0 + t0) = ((s32)(s32)p1 >> 8);
    s32 t1 = *(u32 *)((u8 *)p0 + 0x8);
    *(u32 *)((u8 *)p0 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) + 0x1);
    *(u8 *)((u8 *)*(u32 *)p0 + t1) = p1;
}

#pragma thumb reset
