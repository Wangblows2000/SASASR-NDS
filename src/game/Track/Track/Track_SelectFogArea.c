/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void Track_SelectFogArea(s32 p0, s32 p1) {
    s32 t0 = ((u32)(*(u16 *)((u8 *)(*(u32 *)*(u32 *)((u8 *)p0 + 0x2658) + ((s32)p1 << 5)) + 0x1a) << 0x13) >> 0x1c);
    if (t0 != *(u32 *)((u8 *)p0 + 0x18c)) {
        if (t0 != 0xf) {
            *(u32 *)((u8 *)p0 + 0x18c) = t0;
            *(u16 *)((u8 *)p0 + 0x17c) = *(u16 *)((u8 *)p0 + 0x16c);
            *(u8 *)((u8 *)p0 + 0x17e) = *(u8 *)((u8 *)p0 + 0x16e);
            *(u16 *)((u8 *)p0 + 0x180) = *(u16 *)((u8 *)p0 + 0x170);
            *(u32 *)((u8 *)p0 + 0x184) = *(u32 *)((u8 *)p0 + 0x174);
            *(u32 *)((u8 *)p0 + 0x188) = *(u32 *)((u8 *)p0 + 0x178);
            *(u32 *)((u8 *)p0 + 0x190) = 0x1000;
        }
    }
}

#pragma thumb reset
