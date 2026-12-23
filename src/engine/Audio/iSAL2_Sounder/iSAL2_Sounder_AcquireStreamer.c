/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_AudioManager_AcquireStreamer();
s32 iSAL1_AudioManager_ReleaseStreamer();

s32 iSAL2_Sounder_AcquireStreamer(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x68);
    if (t0 == 0) {
        return 1;
    }
    if (*(u32 *)((u8 *)p0 + 0xd0) != 0) {
        return 1;
    }
    s32 t1 = iSAL1_AudioManager_AcquireStreamer(t0, ((u8 *)p0 + 0xd0));
    if (t1 != 0) {
        return 1;
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0xd0);
    if (t2 == 0) {
        return 1;
    }
    s32 t3 = ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t2 + 0x64))(t2, *(u32 *)((u8 *)p0 + 0x34));
    if (t3 != 0) {
        iSAL1_AudioManager_ReleaseStreamer(*(u32 *)((u8 *)p0 + 0x68), *(u32 *)((u8 *)p0 + 0xd0));
        *(u32 *)((u8 *)p0 + 0xd0) = 0;
        return 1;
    }
    *(u32 *)((u8 *)p0 + 0xd4) = 2;
    return 0;
}

#pragma thumb reset
