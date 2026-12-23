#include <nitro/types.h>

typedef struct {
    u8 pad0[0x10];
    void *f10;
} UnkRes_0202eee0;

typedef struct {
    u8 pad0[0x40];
    UnkRes_0202eee0 *f40;
    u8 pad44[0xc4c - 0x44];
    UnkRes_0202eee0 *fc4c;
    u8 fc50;
} UnkOwner_0202eee0;

typedef struct {
    u8 pad0[0x1c];
    void *f1c;
    u8 pad20[0x74 - 0x20];
    void *f74;
    u8 pad78[0x100 - 0x78];
    UnkOwner_0202eee0 *f100;
    s32 f104;
    s32 f108;
    s32 f10c;
    s32 f110;
    s32 f114;
} UnkStruct_0202eee0;

void AnimPlayer_Play(void *, void *, s32, s32, s32, s32);
void AnimPlayer_SetDefault(void *, void *, s32, s32);

#pragma thumb on
static inline UnkRes_0202eee0 *res_0202eee0(UnkOwner_0202eee0 *w)
{
    if (w->fc50 != 0) {
        return w->fc4c;
    }
    return w->f40;
}

static inline BOOL start_0202eee0(UnkStruct_0202eee0 *o)
{
    if (o->f110 != 0 && o->f1c != NULL && o->f104 <= 5) {
        AnimPlayer_Play(res_0202eee0(o->f100)->f10, o->f1c, 0, 0x1000, o->f104 == 0 ? 2 : 8, 0);
        o->f104 = 5;
        o->f108 = 3;
        return TRUE;
    }
    return FALSE;
}

void RacerAnimator_PlaySpinRight(UnkStruct_0202eee0 *o)
{
    if (o->f114 == 0) {
        if (start_0202eee0(o) && o->f110 != 0 && o->f74 != NULL) {
            AnimPlayer_SetDefault(res_0202eee0(o->f100)->f10, o->f74, 0x1000, 0);
            o->f10c = 0xe;
        }
    }
}
#pragma thumb reset
