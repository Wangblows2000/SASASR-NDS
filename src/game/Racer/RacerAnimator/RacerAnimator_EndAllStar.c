#include <nitro/types.h>

typedef struct {
    u8 pad0[0x10];
    void *f10;
} Mdl_0202f980;

typedef struct {
    u8 pad0[0x40];
    Mdl_0202f980 *f40;
    u8 pad44[0xc4c - 0x44];
    Mdl_0202f980 *fc4c;
    u8 fc50;
} Obj_0202f980;

typedef struct {
    u8 pad0[0x74];
    s32 f74;
    u8 pad78[0xbc - 0x78];
    s32 fbc;
    u8 padc0[0xc4 - 0xc0];
    s32 fc4;
    u8 padc8[0x100 - 0xc8];
    Obj_0202f980 *f100;
    s32 f104;
    s32 f108;
    s32 f10c;
    s32 f110;
    s32 f114;
} UnkStruct_0202f980;

void AnimPlayer_Play(void *m, s32 a, s32 b, s32 c, s32 d, s32 e);
void AnimPlayer_SetDefault(void *m, s32 a, s32 b, s32 c);

#pragma thumb on

static inline Mdl_0202f980 *GetMdl_0202f980(Obj_0202f980 *o)
{
    if (o->fc50)
        return o->fc4c;
    return o->f40;
}

static inline BOOL Start_0202f980(UnkStruct_0202f980 *p)
{
    if (p->f110 != 0 && p->fbc != 0 && p->f104 <= 7) {
        AnimPlayer_Play(GetMdl_0202f980(p->f100)->f10, p->fbc, 2, 0x1000, p->f104 == 0 ? 2 : 8, 0);
        p->f104 = 7;
        p->f108 = 0x17;
        return TRUE;
    }
    return FALSE;
}

void RacerAnimator_EndAllStar(UnkStruct_0202f980 *p)
{
    if (p->f114 != 3)
        return;
    p->f114 = 4;
    if (!Start_0202f980(p))
        p->f114 = 0;
    if (p->fc4 == 0 && p->f110 != 0 && p->f74 != 0) {
        AnimPlayer_SetDefault(GetMdl_0202f980(p->f100)->f10, p->f74, 0x1000, 0);
        p->f10c = 0xe;
    }
}

#pragma thumb reset
