#include <nitro/types.h>

typedef struct {
    u8 pad0[0x18];
    s32 type;
    s32 sub;
    u8 pad20[0x28 - 0x20];
} UnkEnt_02012364;

typedef struct {
    s32 cur;
    u8 pad4[8];
    UnkEnt_02012364 *tab;
} UnkG_02012364;

extern UnkG_02012364 *gTrackTable;

typedef struct {
    u8 pad0[8];
    u8 b8;
    u8 pad9[3];
    s32 fc;
    s32 f10;
    s32 f14;
    u8 pad18[0x24];
    s32 f3c;
    s32 f40;
    u8 b44;
} UnkStruct_02012364;

static inline UnkEnt_02012364 *CurEnt(void)
{
    return &gTrackTable->tab[gTrackTable->cur];
}

#pragma thumb on
void OrbitCamera_StartIntro(UnkStruct_02012364 *p)
{
    p->b8 = 1;
    p->f14 = 0xF0000;
    p->f40 = 0xFA00;
    p->f3c = 0xFFFF;
    p->fc = 0;
    p->f10 = 0;
    {
        UnkEnt_02012364 *e = CurEnt();
        if (e->type == 4 && e->sub == 0)
            p->b44 = 1;
    }
    {
        UnkEnt_02012364 *e = CurEnt();
        if (e->type == 3 && e->sub == 2)
            p->b44 = 1;
    }
}
#pragma thumb reset
