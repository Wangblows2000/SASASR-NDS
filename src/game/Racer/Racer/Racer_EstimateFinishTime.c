#include <nitro/types.h>

typedef struct {
    u8 pad0[0x1c];
    fx32 f1c;
} UnkEntry_02029850;

typedef struct {
    u8 pad0[4];
    s32 f4;
} UnkStruct_02105e50_02029850;

typedef struct {
    u8 pad0[0x48];
    s32 f48;
} UnkStruct_02105d50_02029850;

typedef struct {
    u8 pad0[0xaa8];
    s32 faa8;
    u8 padaac[0xac0 - 0xaac];
    s32 fac0;
    s32 fac4;
    u8 padac8[0xb50 - 0xac8];
    s32 fb50;
    fx32 fb54;
} UnkStruct_02029850;

extern u8 *gTrack;
extern u8 *gGameData;
extern UnkStruct_02105e50_02029850 data_02105e50;
extern UnkStruct_02105d50_02029850 data_02105d50;

fx32 FX_Mul(fx32 a, fx32 b);
s32 Track_GetPrevPathNode(u8 *p, s32 i);
fx32 FX_Div(fx32 a, fx32 b);

#pragma thumb on
static inline UnkEntry_02029850 *GetEntry_02029850(u8 *g, s32 i)
{
    return &(**(UnkEntry_02029850 ***)(g + 0x2658))[i];
}

void Racer_EstimateFinishTime(UnkStruct_02029850 *self, s32 a1)
{
    fx32 len;
    s32 lap;
    fx32 base;
    fx32 cur;
    fx32 pos;
    fx32 d;
    fx32 tot;
    fx32 x;

    len = *(fx32 *)(gTrack + 0x2720);
    if (self->fac4 != 1)
        lap = self->fac0 - 1;
    else
        lap = self->fac0;
    base = FX_Mul(len, lap << 12);
    if (self->fb50 == 0)
        cur = len;
    else
        cur = GetEntry_02029850(gTrack, self->fb50)->f1c;
    pos = GetEntry_02029850(gTrack, Track_GetPrevPathNode(gTrack, self->fb50))->f1c;
    d = FX_Mul(self->fb54, cur - pos);
    base = base + pos;
    x = base + d;
    tot = len * *(s32 *)(gGameData + 0xb10);
    if (data_02105e50.f4 == x)
        x = len / data_02105d50.f48;
    self->faa8 = FX_Mul(FX_Div(tot, x), a1 << 12) >> 12;
}
#pragma thumb reset
