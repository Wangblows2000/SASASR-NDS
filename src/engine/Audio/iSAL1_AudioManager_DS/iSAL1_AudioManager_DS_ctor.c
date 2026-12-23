#include <nitro/types.h>

typedef struct {
    void **arr;
    s32 count;
    s32 cap;
    s32 cur;
} UnkSet_020599b8;

typedef struct {
    void *vt;
    u8 pad4[0x2c];
    UnkSet_020599b8 set[5];
    u8 pad80[0x81a0];
    u8 f8220;
} UnkStruct_020599b8;

extern u8 iSAL1_AudioManager_DS_vtable[];
extern char gAudioRootPath[];
UnkStruct_020599b8 *iSAL1_AudioManager_ctor(UnkStruct_020599b8 *o);
void AudioUtil_StrNCpy(char *dst, const char *src, s32 n);
void *Audio_Alloc(s32 a, s32 size, s32 b);

#pragma thumb on
UnkStruct_020599b8 *iSAL1_AudioManager_DS_ctor(UnkStruct_020599b8 *o, s32 unused, const char *name) {
    void **p;
    s32 i;
    iSAL1_AudioManager_ctor(o);
    o->vt = iSAL1_AudioManager_DS_vtable;
    if (name != NULL) {
        AudioUtil_StrNCpy(gAudioRootPath, name, 0x40);
    } else {
        gAudioRootPath[0] = 0;
    }
    p = Audio_Alloc(4, 8, 0);
    if (p != NULL) {
        *p = NULL;
    }
    o->set[0].arr = p;
    for (i = 0; i < 8; i++) {
        o->set[0].arr[i] = NULL;
    }
    o->set[0].cap = 8;
    p = Audio_Alloc(4, 200, 0);
    if (p != NULL) {
        *p = NULL;
    }
    o->set[3].arr = p;
    for (i = 0; i < 200; i++) {
        o->set[3].arr[i] = NULL;
    }
    o->set[3].cap = 200;
    o->f8220 = 0;
    return o;
}
#pragma thumb reset
