#include <nitro/types.h>

typedef struct {
    s32 f0;
    void *f4;
} UnkEnt_0202fc24;

typedef struct {
    u8 pad0[0xc51];
    u8 fc51;
} UnkOwner_0202fc24;

typedef struct {
    UnkEnt_0202fc24 tab[32];
    UnkOwner_0202fc24 *f100;
    u8 pad104[0x118 - 0x104];
    u8 f118;
} UnkStruct_0202fc24;

typedef struct {
    u8 f0;
} UnkGlob_0202fc24;

extern u8 sSharedAnimBufferUsed[];
extern UnkGlob_0202fc24 sSharedAnimBuffers;

void ModelAnim_ClearData(void *);

#pragma thumb on
void RacerAnimator_ReleaseSharedAnims(UnkStruct_0202fc24 *o)
{
    s32 i;
    for (i = 25; i < 32; i++) {
        if (o->tab[i].f4 != NULL) {
            ModelAnim_ClearData(o->tab[i].f4);
        }
    }
    for (i = 0; i < 8; i++) {
        sSharedAnimBufferUsed[i] = 0;
    }
    if (o->f100->fc51 != 0 && o->tab[22].f4 != NULL) {
        ModelAnim_ClearData(o->tab[22].f4);
    }
    if (o->tab[23].f4 != NULL) {
        ModelAnim_ClearData(o->tab[23].f4);
    }
    sSharedAnimBuffers.f0 = 0;
    o->f118 = 0;
}
#pragma thumb reset
