#include <nitro/types.h>

typedef struct {
    u8 pad0[0xcc];
    void *fcc;
    void *fd0;
    void *fd4;
    void *fd8;
    u8 paddc[4];
    s32 fe0;
} UnkStruct_020575d8;

typedef struct {
    u8 pad0[0xc];
    void *fc;
    u8 pad10[0x1c];
    void *f2c;
} UnkStruct_02109308;

extern UnkStruct_02109308 sAudioHeapNames;
void iSAudioHeap_Lock(void *p);
void iSAudioHeap_GiveRemainingTo(void *p, void *q);
void iSAudioHeapMan_SetActiveDataHeapById(void *p);
void iSAudioHeapMan_SetActiveSramHeapById(void *p);

#pragma thumb on
s32 iSAL1_AudioManager_StartGameHeaps(UnkStruct_020575d8 *o) {
    UnkStruct_02109308 *g;
    if (o->fd4 == NULL) {
        return 1;
    }
    if (o->fe0 != 1) {
        return 1;
    }
    iSAudioHeap_Lock(o->fd4);
    iSAudioHeap_GiveRemainingTo(o->fd4, o->fd8);
    iSAudioHeap_Lock(o->fcc);
    iSAudioHeap_GiveRemainingTo(o->fcc, o->fd0);
    g = &sAudioHeapNames;
    iSAudioHeapMan_SetActiveDataHeapById(g->fc);
    iSAudioHeapMan_SetActiveSramHeapById(g->f2c);
    o->fe0 = 2;
    return 0;
}
#pragma thumb reset
