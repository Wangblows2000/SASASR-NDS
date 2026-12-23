/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void NetEliminatorMode_OnNetRacerFinished(u8 *p0, s32 p1, u8 *p2) {
    if (*(u32 *)((u8 *)p2 + 0x14) != 0) {
        if (*(u8 *)((u8 *)p1 + 0xace) == 0) {
            *(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x8) + 0x810) = 0;
            s32 t0 = *(u32 *)p2;
            if ((u32)*(u32 *)((u8 *)p0 + 0xc) < (u32)t0) {
                *(u32 *)((u8 *)p0 + 0xc) = t0;
            }
        }
    }
}

#pragma thumb reset
