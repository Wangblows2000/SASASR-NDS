#include <nitro/types.h>

typedef struct {
    u8 pad0[0x10];
    void *f10;
} UnkRes_0202f778;

typedef struct {
    u8 pad0[0x40];
    UnkRes_0202f778 *f40;
    u8 pad44[0xc4c - 0x44];
    UnkRes_0202f778 *fc4c;
    u8 fc50;
} UnkOwner_0202f778;

typedef struct {
    u8 pad0[0x9c - 0x0];
    void *f9c;
    u8 pada0[0x100 - 0xa0];
    UnkOwner_0202f778 *f100;
    s32 f104;
    s32 f108;
    s32 f10c;
    s32 f110;
    s32 f114;
    u8 f118;
    u8 f119;
    u8 f11a;
    u8 f11b;
} UnkStruct_0202f778;

void AnimPlayer_Play(void *, void *, s32, s32, s32, s32);
void AnimPlayer_PlayDefault(void *, s32);


#pragma thumb on
static inline UnkRes_0202f778 *res_0202f778(UnkOwner_0202f778 *w)
{
    if (w->fc50 != 0) {
        return w->fc4c;
    }
    return w->f40;
}

static inline BOOL start_0202f778(UnkStruct_0202f778 *o)
{
    if (o->f110 != 0 && o->f9c != NULL && o->f104 <= 3) {
        AnimPlayer_Play(res_0202f778(o->f100)->f10, o->f9c, 0, 0x1000, o->f104 == 0 ? 2 : 8, 0);
        o->f104 = 3;
        o->f108 = 0x13;
        return TRUE;
    }
    return FALSE;
}

BOOL RacerAnimator_PlayTrick(UnkStruct_0202f778 *o)
{
    if (o->f114 != 0) {
        return FALSE;
    }
    if (o->f104 == 5) {
        return FALSE;
    }
    AnimPlayer_PlayDefault(res_0202f778(o->f100)->f10, 0);
    return start_0202f778(o);
}
#pragma thumb reset
