#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02118b74 {
    u8 pad0[4];
    void *f4;
} UnkStruct_02118b74;

extern UnkStruct_02118b74 sOwnsSramMemory;
void iSAL1_AudioManager_SetMasterAttenuation(void *o, void *a);

s32 STAudio_SetMasterAttenuation(void *a) {
    void *p = sOwnsSramMemory.f4;
    if (p) {
        iSAL1_AudioManager_SetMasterAttenuation(p, a);
        return 0;
    }
}

#pragma thumb reset
