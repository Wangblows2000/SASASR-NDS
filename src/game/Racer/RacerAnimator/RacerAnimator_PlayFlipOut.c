#include <nitro/types.h>

typedef struct {
    u8 pad0[0x10];
    void *f10;
} UnkRes_0202ef90;

typedef struct {
    u8 pad0[0x40];
    UnkRes_0202ef90 *f40;
    u8 pad44[0xc4c - 0x44];
    UnkRes_0202ef90 *fc4c;
    u8 fc50;
} UnkOwner_0202ef90;

typedef struct {
    u8 pad0[0xc];
    void *fc;
    u8 pad10[0x74 - 0x10];
    void *f74;
    u8 pad78[0x100 - 0x78];
    UnkOwner_0202ef90 *f100;
    s32 f104;
    s32 f108;
    s32 f10c;
    s32 f110;
    s32 f114;
} UnkStruct_0202ef90;

void AnimPlayer_Play(void *, void *, s32, s32, s32, s32);

#pragma thumb on
static inline UnkRes_0202ef90 *res_0202ef90(UnkOwner_0202ef90 *w)
{
    if (w->fc50 != 0) {
        return w->fc4c;
    }
    return w->f40;
}

static inline BOOL start_0202ef90(UnkStruct_0202ef90 *o)
{
    if (o->f110 != 0 && o->fc != NULL && o->f104 <= 5) {
        AnimPlayer_Play(res_0202ef90(o->f100)->f10, o->fc, 0, 0x1000, o->f104 == 0 ? 2 : 8, 0);
        o->f104 = 5;
        o->f108 = 1;
        return TRUE;
    }
    return FALSE;
}

void RacerAnimator_PlayFlipOut(UnkStruct_0202ef90 *o)
{
    if (o->f114 == 0) {
        start_0202ef90(o);
    }
}
#pragma thumb reset
