#include <nitro/types.h>
#include "w16/res.h"

typedef struct {
    u8 pad0[0x80];
    void **f80;
    void **f84;
    u8 pad88[0x48];
    UnkRes_w16 *fd0;
    UnkRes_w16 *fd4;
    UnkRes_w16 *fd8;
    u8 fdc;
} UnkStruct_020578e0;

extern u16 gAudioSramAlign;
u32 iSAudioHeap_GetRemaining(UnkRes_w16 *r);
s32 iSAudioHeap_Alloc(UnkRes_w16 *r, u32 size, u32 align);
void iSAudioHeap_SetMemory(void *p, s32 a, u32 b);
void iSAudioHeap_Lock(void *p);
void iSAudioHeapMan_SetActiveDataHeap(void *p);
void iSAudioHeapMan_SetActiveSramHeap(void *p);

static inline void *getA_020578e0(UnkStruct_020578e0 *o, u32 i) {
    if (i >= o->fdc) return NULL;
    if (o->f80 == NULL) return NULL;
    return o->f80[i];
}
static inline void *getB_020578e0(UnkStruct_020578e0 *o, u32 i) {
    if (i >= o->fdc) return NULL;
    if (o->f84 == NULL) return NULL;
    return o->f84[i];
}

#pragma thumb on
s32 iSAL1_AudioManager_CreateSubHeaps(UnkStruct_020578e0 *o, u32 n) {
    u32 a;
    u32 b;
    u32 sa;
    u32 sb;
    void *firstA;
    void *firstB;
    u8 i;

    if (n > o->fdc) {
        return 1;
    }
    if (o->fd4->loaded == 0) {
        return 1;
    }
    a = iSAudioHeap_GetRemaining(o->fd8);
    b = iSAudioHeap_GetRemaining(o->fd0);
    if (a == 0 || b == 0) {
        return 1;
    }
    sa = a / n;
    sa &= ~3;
    sb = b / n;
    sb &= ~3;
    if (sa == 0 || sb == 0) {
        return 1;
    }
    firstA = NULL;
    firstB = NULL;
    for (i = 0; i < n; i++) {
        s32 p = iSAudioHeap_Alloc(o->fd8, sa, 4);
        void *e = getA_020578e0(o, i);
        if (e != NULL) {
            iSAudioHeap_SetMemory(e, p, sa);
            iSAudioHeap_Lock(e);
            if (i == 0) {
                firstA = e;
            }
        }
        p = iSAudioHeap_Alloc(o->fd0, sb, gAudioSramAlign);
        e = getB_020578e0(o, i);
        if (e != NULL) {
            iSAudioHeap_SetMemory(e, p, sb);
            iSAudioHeap_Lock(e);
            if (i == 0) {
                firstB = e;
            }
        }
    }
    iSAudioHeap_Lock(o->fd8);
    iSAudioHeap_Lock(o->fd0);
    if (firstA != NULL) {
        iSAudioHeapMan_SetActiveDataHeap(firstA);
    }
    if (firstB != NULL) {
        iSAudioHeapMan_SetActiveSramHeap(firstB);
    }
    return 0;
}
#pragma thumb reset
