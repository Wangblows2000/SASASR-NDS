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

extern u8 *data_027e0070;
extern u8 *data_027e0064;
extern UnkStruct_02105e50_02029850 data_02105e50;
extern UnkStruct_02105d50_02029850 data_02105d50;

fx32 func_020ce1a4(fx32 a, fx32 b);
s32 func_02033cbc(u8 *p, s32 i);
fx32 func_020cd8e8(fx32 a, fx32 b);

#pragma thumb on
static inline UnkEntry_02029850 *GetEntry_02029850(u8 *g, s32 i)
{
    return &(**(UnkEntry_02029850 ***)(g + 0x2658))[i];
}

void func_02029850(UnkStruct_02029850 *self, s32 a1)
{
    fx32 len;
    s32 lap;
    fx32 base;
    fx32 cur;
    fx32 pos;
    fx32 d;
    fx32 tot;
    fx32 x;

    len = *(fx32 *)(data_027e0070 + 0x2720);
    if (self->fac4 != 1)
        lap = self->fac0 - 1;
    else
        lap = self->fac0;
    base = func_020ce1a4(len, lap << 12);
    if (self->fb50 == 0)
        cur = len;
    else
        cur = GetEntry_02029850(data_027e0070, self->fb50)->f1c;
    pos = GetEntry_02029850(data_027e0070, func_02033cbc(data_027e0070, self->fb50))->f1c;
    d = func_020ce1a4(self->fb54, cur - pos);
    base = base + pos;
    x = base + d;
    tot = len * *(s32 *)(data_027e0064 + 0xb10);
    if (data_02105e50.f4 == x)
        x = len / data_02105d50.f48;
    self->faa8 = func_020ce1a4(func_020cd8e8(tot, x), a1 << 12) >> 12;
}
#pragma thumb reset
