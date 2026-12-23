/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sOwnsSramMemory[];
s32 iSAL1_AudioManager_FindSceneItem();

s32 STAudio_FindSceneItem(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)sOwnsSramMemory + 0x4);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = iSAL1_AudioManager_FindSceneItem(t0, p0);
    return t1;
}

#pragma thumb reset
