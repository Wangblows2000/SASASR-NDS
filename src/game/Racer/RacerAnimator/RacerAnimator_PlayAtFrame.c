#include <nitro/types.h>

typedef struct { u8 pad0[0x10]; void *f10; } UnkRes_0202fc90;
typedef struct { u8 pad0[0x40]; UnkRes_0202fc90 *f40; } UnkOwner_0202fc90;

typedef struct {
    s32 f0;
    void *f4;
} UnkEnt_0202fc90;

typedef struct {
    UnkEnt_0202fc90 tab[32];
    UnkOwner_0202fc90 *f100;
    s32 f104;
    s32 f108;
    s32 f10c;
    s32 f110;
} UnkStruct_0202fc90;

extern s32 kRacerAnimPriority[];

BOOL AnimPlayer_PlayAtFrame(void *, void *, s32, s32, s32, s32, s32);

#pragma thumb on
void RacerAnimator_PlayAtFrame(UnkStruct_0202fc90 *o, s32 idx, s32 arg)
{
    s32 v;
    if (idx < 32) {
        v = kRacerAnimPriority[idx];
    } else {
        v = 0;
    }
    if (o->f110 != 0 && o->tab[idx].f4 != NULL) {
        if (AnimPlayer_PlayAtFrame(o->f100->f40->f10, o->tab[idx].f4, 0, 0x1000, v == 0 ? 0 : 8, arg, 0)) {
            o->f104 = v;
            o->f108 = idx;
        }
    }
}
#pragma thumb reset
