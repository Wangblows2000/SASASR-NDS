#include <nitro/types.h>
#include "engine/Audio/STAudio.h"
#include "engine/Audio/iSAL1_AudioManager.h"

typedef struct UnkObj_w17 UnkObj_w17;

#pragma thumb on

s32 STAudio_GetManager(void) {
    return *(u32 *)((u8 *)((u8 *)&sOwnsSramMemory) + 0x4);
}

s32 STAudio_FindSceneItem(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sOwnsSramMemory) + 0x4);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = (s32)iSAL1_AudioManager_FindSceneItem((UnkObj_w17 *)t0, p0);
    return t1;
}

void SounderCacheEntry_ctor(u8 *p0) {
    *(u32 *)p0 = -1;
}

s32 _ZdaPv();

s32 SounderCache_dtor(u8 *p0) {
    _ZdaPv(*(u32 *)((u8 *)p0 + 0x8));
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    return (s32)p0;
}

#pragma thumb reset

