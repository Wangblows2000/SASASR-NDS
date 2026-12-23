/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void iSAL1_AudioManager_Reset(s32 p0) {
    *(u32 *)((u8 *)p0 + 0x8c) = 0x1000;
    *(u16 *)((u8 *)p0 + 0x90) = 0;
    *(u8 *)((u8 *)p0 + 0x92) = 0;
    *(u8 *)((u8 *)p0 + 0xc8) = 1;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x94);
    if (t0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x8))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x8));
    }
    *(u16 *)((u8 *)p0 + 0x88) = 0;
}

#pragma thumb reset
