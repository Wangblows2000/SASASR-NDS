#include <nitro/types.h>

typedef struct {
    u8 pad0[0x10];
    void *f10;
} UnkRes_0202fb04;

typedef struct {
    u8 pad0[0x40];
    UnkRes_0202fb04 *f40;
    u8 pad44[0x83c - 0x44];
    s32 f83c;
    u8 pad840[0xc4c - 0x840];
    UnkRes_0202fb04 *fc4c;
    u8 fc50;
} UnkOwner_0202fb04;


typedef struct {
    u8 pad0[0xec];
    void *fec;
    u8 padf0[0xfc - 0xf0];
    void *ffc;
    UnkOwner_0202fb04 *f100;
    s32 f104;
    s32 f108;
    s32 f10c;
    s32 f110;
    s32 f114;
    u8 f118;
    u8 f119;
    u8 f11a;
    u8 f11b;
} UnkStruct_0202fb04;

void AnimPlayer_Play(void *, void *, s32, s32, s32, s32);
void AnimPlayer_SetDefault(void *, void *, s32, s32);

#pragma thumb on
static inline UnkRes_0202fb04 *res_0202fb04(UnkOwner_0202fb04 *w)
{
    if (w->fc50 != 0) {
        return w->fc4c;
    }
    return w->f40;
}

static inline BOOL start_0202fb04(UnkStruct_0202fb04 *o)
{
    if (o->f110 != 0 && o->ffc != NULL && o->f104 <= 7) {
        AnimPlayer_Play(res_0202fb04(o->f100)->f10, o->ffc, 0, 0x1000, o->f104 == 0 ? 2 : 8, 0);
        o->f104 = 7;
        o->f108 = 0x1f;
        return TRUE;
    }
    return FALSE;
}

void RacerAnimator_PlayAllStarAction2(UnkStruct_0202fb04 *o)
{
    if (o->f114 == 3) {
        start_0202fb04(o);
        if (o->f100->f83c == 7 && o->f110 != 0 && o->fec != NULL) {
            AnimPlayer_SetDefault(res_0202fb04(o->f100)->f10, o->fec, 0x1000, 0);
            o->f10c = 0x1d;
        }
    }
}
#pragma thumb reset
