#include <nitro/types.h>

typedef struct {
    u8 pad0[0x10];
    void *f10;
} UnkRes_0202fa48;

typedef struct {
    u8 pad0[0x40];
    UnkRes_0202fa48 *f40;
    u8 pad44[0x83c - 0x44];
    s32 f83c;
    u8 pad840[0xc4c - 0x840];
    UnkRes_0202fa48 *fc4c;
    u8 fc50;
} UnkOwner_0202fa48;


typedef struct {
    u8 pad0[0xcc - 0x0];
    void *fcc;
    u8 padd0[0xf4 - 0xd0];
    void *ff4;
    u8 padf8[0x100 - 0xf8];
    UnkOwner_0202fa48 *f100;
    s32 f104;
    s32 f108;
    s32 f10c;
    s32 f110;
    s32 f114;
    u8 f118;
    u8 f119;
    u8 f11a;
    u8 f11b;
} UnkStruct_0202fa48;

void AnimPlayer_Play(void *, void *, s32, s32, s32, s32);
void AnimPlayer_SetDefault(void *, void *, s32, s32);

#pragma thumb on
static inline UnkRes_0202fa48 *res_0202fa48(UnkOwner_0202fa48 *w)
{
    if (w->fc50 != 0) {
        return w->fc4c;
    }
    return w->f40;
}

static inline BOOL start_0202fa48(UnkStruct_0202fa48 *o)
{
    if (o->f110 != 0 && o->ff4 != NULL && o->f104 <= 7) {
        AnimPlayer_Play(res_0202fa48(o->f100)->f10, o->ff4, 0, 0x1000, o->f104 == 0 ? 2 : 8, 0);
        o->f104 = 7;
        o->f108 = 0x1e;
        return TRUE;
    }
    return FALSE;
}

void RacerAnimator_PlayAllStarAction(UnkStruct_0202fa48 *o)
{
    if (o->f114 == 3) {
        start_0202fa48(o);
        if (o->f100->f83c == 7 && o->f110 != 0 && o->fcc != NULL) {
            AnimPlayer_SetDefault(res_0202fa48(o->f100)->f10, o->fcc, 0x1000, 0);
            o->f10c = 0x19;
        }
    }
}
#pragma thumb reset
