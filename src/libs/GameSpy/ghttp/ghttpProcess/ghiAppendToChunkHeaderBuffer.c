/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 memcpy();

void ghiAppendToChunkHeaderBuffer(s32 p0, s32 p1, s32 p2) {
    if ((s32)p2 != 0) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x144);
        if (t0 < 0xa) {
            s32 v1 = (0xa - t0);
            if ((0xa - t0) >= (s32)p2) {
                v1 = (s32)p2;
            }
            memcpy(((s32)((u8 *)p0 + 0x138) + t0), p1, v1);
            s32 t2 = (*(u32 *)((u8 *)p0 + 0x144) + v1);
            *(u32 *)((u8 *)p0 + 0x144) = t2;
            *(u8 *)((u8 *)((s32)p0 + t2) + 0x138) = 0;
        }
    }
}

#pragma thumb reset
