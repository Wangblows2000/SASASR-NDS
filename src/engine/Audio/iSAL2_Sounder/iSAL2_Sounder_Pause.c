/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL2_Noise_Pause();

s32 iSAL2_Sounder_Pause(s32 p0) {
    s32 t0 = iSAL2_Noise_Pause();
    if (t0 != 0) {
        return 1;
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0xcc);
    if (t1 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t1 + 0x3c))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x3c));
        return 0;
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0xd0);
    if (t2 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t2 + 0x3c))(t2, *(u32 *)((u8 *)*(u32 *)t2 + 0x3c));
        return 0;
    }
    return 1;
}

#pragma thumb reset
