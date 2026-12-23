#include <nitro/types.h>

typedef struct {
    u8 pad0[0x80];
    void **f80;
    void **f84;
    u8 pad88[0x54];
    u8 fdc;
} UnkStruct_func_02057b1c;

static inline void *getA_func_02057b1c(UnkStruct_func_02057b1c *o, u32 i) {
    if (i >= o->fdc) return NULL;
    if (o->f80 == NULL) return NULL;
    return o->f80[i];
}
static inline void *getB_func_02057b1c(UnkStruct_func_02057b1c *o, u32 i) {
    if (i >= o->fdc) return NULL;
    if (o->f84 == NULL) return NULL;
    return o->f84[i];
}

void iSAudioHeap_Unlock(void *p);

#pragma thumb on
s32 iSAL1_AudioManager_UnlockSubHeap(UnkStruct_func_02057b1c *o, u32 i) {
    void *a = getA_func_02057b1c(o, i);
    void *b;
    if (a == NULL) {
        return 1;
    }
    b = getB_func_02057b1c(o, i);
    if (b == NULL) {
        return 1;
    }
    iSAudioHeap_Unlock(a);
    iSAudioHeap_Unlock(b);
    return 0;
}
#pragma thumb reset
