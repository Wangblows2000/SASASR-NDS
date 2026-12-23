#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    s8 f1;
    u8 f2;
    u8 pad3;
    void *f4;
    void *f8;
    u32 fc;
    void *f10;
    u32 f14;
} UnkStruct_02118b74;

extern UnkStruct_02118b74 sOwnsSramMemory;
extern u16 gAudioSramAlign;

void *_Znam(u32 size);

s32 STAudio_InitMemory(u16 a, u32 size1, u32 size2, void *buf1, void *buf2, s8 f) {
    sOwnsSramMemory.f4 = NULL;
    sOwnsSramMemory.f2 = 0;
    sOwnsSramMemory.f0 = 0;
    gAudioSramAlign = a;
    sOwnsSramMemory.fc = size1;
    if (buf1 != NULL) {
        sOwnsSramMemory.f10 = buf1;
    } else {
        sOwnsSramMemory.f10 = _Znam(size1);
        if (sOwnsSramMemory.f10 == NULL) {
            return 1;
        }
        sOwnsSramMemory.f2 = 1;
    }
    sOwnsSramMemory.f14 = size2;
    if (buf2 != NULL) {
        sOwnsSramMemory.f8 = buf2;
    } else {
        sOwnsSramMemory.f8 = _Znam(size2);
        if (sOwnsSramMemory.f8 == NULL) {
            return 1;
        }
        sOwnsSramMemory.f0 = 1;
    }
    sOwnsSramMemory.f1 = f;
    return 0;
}

#pragma thumb reset
