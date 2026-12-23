#include <nitro/types.h>

typedef struct {
    u8 pad0[0x80];
    void **f80;
    void **f84;
    u8 pad88[0x54];
    u8 fdc;
} UnkStruct_02057a40;

void iSAudioHeapMan_SetActiveDataHeap(void *p);
void iSAudioHeapMan_SetActiveSramHeap(void *p);

static inline void *getA_02057a40(UnkStruct_02057a40 *o, u32 i) {
    if (i >= o->fdc) return NULL;
    if (o->f80 == NULL) return NULL;
    return o->f80[i];
}
static inline void *getB_02057a40(UnkStruct_02057a40 *o, u32 i) {
    if (i >= o->fdc) return NULL;
    if (o->f84 == NULL) return NULL;
    return o->f84[i];
}
#pragma thumb on
s32 iSAL1_AudioManager_SetActiveSubHeap(UnkStruct_02057a40 *o, u32 i) {
    void *p = getA_02057a40(o, i);
    if (p != NULL) {
        iSAudioHeapMan_SetActiveDataHeap(p);
    } else {
        return 1;
    }
    p = getB_02057a40(o, i);
    if (p != NULL) {
        iSAudioHeapMan_SetActiveSramHeap(p);
    } else {
        return 1;
    }
    return 0;
}
#pragma thumb reset
