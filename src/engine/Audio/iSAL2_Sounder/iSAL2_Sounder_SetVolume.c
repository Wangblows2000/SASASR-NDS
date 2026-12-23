/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_PlaybackItem_SetVolume();

s32 iSAL2_Sounder_SetVolume(s32 p0, s32 p1) {
    iSAL1_PlaybackItem_SetVolume();
    s32 t0 = *(u32 *)((u8 *)p0 + 0xd0);
    if (t0 != 0) {
        s32 t1 = ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x18))(t0, p1);
        if (t1 != 0) {
            return 1;
        }
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0xcc);
    if (t2 != 0) {
        s32 t3 = ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t2 + 0x18))(t2, p1);
        if (t3 != 0) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
