/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_AudioManager_Unlock(u8 *p0, s32 p1) {
    if ((s32)p1 < 5) {
        s32 t0 = ((s32 (*)())*(u32 *)(*(u32 *)p0 + 0x90))(p0, p1, *(u32 *)(*(u32 *)p0 + 0x90));
        return t0;
    }
    return 0;
}

#pragma thumb reset
