#include <nitro/types.h>

typedef struct {
    u8 pad0[0x1c];
    s32 f1c;
} UnkSnd_0202fbc0;

typedef struct {
    s32 f0;
    UnkSnd_0202fbc0 *f4;
} UnkEnt_0202fbc0;

typedef struct {
    UnkEnt_0202fbc0 tab[32];
} UnkStruct_0202fbc0;

typedef struct {
    s32 f0;
    void **f4;
} UnkGlob_0202fbc0;

extern s32 kSharedAnimBufferSizes[];
extern u8 sSharedAnimBufferUsed[];
extern UnkGlob_0202fbc0 sSharedAnimBuffers;

void ModelAnim_ReadInto(UnkSnd_0202fbc0 *, void *, s32);

#pragma thumb on
void RacerAnimator_LoadSharedAnim(UnkStruct_0202fbc0 *o, s32 idx)
{
    s32 i;
    UnkSnd_0202fbc0 *p;
    s32 best;
    s32 minv;
    s32 t;
    p = o->tab[idx].f4;
    best = -1;
    minv = 1000000;
    if (p != NULL) {
        t = p->f1c;
        for (i = 0; i < 8; i++) {
            if (sSharedAnimBufferUsed[i] == 0 && kSharedAnimBufferSizes[i] >= t && kSharedAnimBufferSizes[i] < minv) {
                best = i;
                minv = kSharedAnimBufferSizes[i];
            }
        }
        if (best >= 0) {
            ModelAnim_ReadInto(p, sSharedAnimBuffers.f4[best], kSharedAnimBufferSizes[best]);
            sSharedAnimBufferUsed[best] = 1;
        }
    }
}
#pragma thumb reset
