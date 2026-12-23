/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void Hud_QueueMessage(s32 p0, s32 p1, s32 p2) {
    s32 v0 = (s32)p2;
    if ((s32)p2 == 0) {
        v0 = (v0 + 0x1);
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x80);
    if (t1 < 4) {
        s32 t2 = (*(u32 *)((u8 *)p0 + 0x84) + t1);
        s32 v3 = t2;
        if (t2 >= 4) {
            v3 = (v3 - 0x4);
        }
        *(u32 *)((u8 *)((s32)p0 + (0xc * v3)) + 0x50) = p1;
        *(u32 *)((u8 *)((s32)p0 + (0xc * v3)) + 0x54) = -1;
        *(u32 *)((u8 *)((s32)p0 + (0xc * v3)) + 0x58) = v0;
        *(u32 *)((u8 *)p0 + 0x80) = (*(u32 *)((u8 *)p0 + 0x80) + 0x1);
    }
}

#pragma thumb reset
