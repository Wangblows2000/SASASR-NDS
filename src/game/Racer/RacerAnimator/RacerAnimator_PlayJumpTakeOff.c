#include <nitro/types.h>

typedef struct {
    u8 pad0[0x10];
    void *f10;
} UnkRes_0202f60c;

typedef struct {
    u8 pad0[0x40];
    UnkRes_0202f60c *f40;
    u8 pad44[0xc4c - 0x44];
    UnkRes_0202f60c *fc4c;
    u8 fc50;
} UnkOwner_0202f60c;

typedef struct {
    u8 pad0[0x8c - 0x0];
    void *f8c;
    u8 pad90[0xa4 - 0x90];
    void *fa4;
    u8 pada8[0x100 - 0xa8];
    UnkOwner_0202f60c *f100;
    s32 f104;
    s32 f108;
    s32 f10c;
    s32 f110;
    s32 f114;
    u8 f118;
    u8 f119;
    u8 f11a;
    u8 f11b;
} UnkStruct_0202f60c;

void AnimPlayer_Play(void *, void *, s32, s32, s32, s32);
void AnimPlayer_SetDefault(void *, void *, s32, s32);

#pragma thumb on
static inline UnkRes_0202f60c *res_0202f60c(UnkOwner_0202f60c *w)
{
    if (w->fc50 != 0) {
        return w->fc4c;
    }
    return w->f40;
}

static inline BOOL start_0202f60c(UnkStruct_0202f60c *o)
{
    if (o->f110 != 0 && o->f8c != NULL && o->f104 <= 3) {
        AnimPlayer_Play(res_0202f60c(o->f100)->f10, o->f8c, 0, 0x1000, o->f104 == 0 ? 2 : 8, 0);
        o->f104 = 3;
        o->f108 = 0x11;
        return TRUE;
    }
    return FALSE;
}

void RacerAnimator_PlayJumpTakeOff(UnkStruct_0202f60c *o)
{
    if (o->f114 == 0) {
        if (start_0202f60c(o) && o->f110 != 0 && o->fa4 != NULL) {
            AnimPlayer_SetDefault(res_0202f60c(o->f100)->f10, o->fa4, 0x1000, 0);
            o->f10c = 0x14;
        }
    }
}
#pragma thumb reset
