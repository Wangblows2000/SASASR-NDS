/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_AudioManager_LoadChannelDataFile(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = ((s32 (*)())*(u32 *)(*(u32 *)p0 + 0x84))(p0, p1, p2, *(u32 *)(*(u32 *)p0 + 0x84));
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
