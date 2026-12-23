#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0210a51c {
    u8 pad0[0xc];
    s32 fc;
} UnkStruct_0210a51c;

extern UnkStruct_0210a51c sAudioManagerStatics;
s32 AudioManager_PlayEffect(void *a, void *b, s32 c, s32 d, void *e);

s32 AudioManager_PlayEffect2D(void *a, void *b) {
    u8 buf[0xc];
    return AudioManager_PlayEffect(a, b, sAudioManagerStatics.fc, 0, buf);
}

#pragma thumb reset
