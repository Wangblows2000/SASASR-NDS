#include <nitro/types.h>

typedef struct { s32 x, y, z; } Vec_02031d88;

typedef struct {
    u8 pad0[0x2c];
    s32 f2c;
    s32 f30;
    s32 f34;
    u8 pad38[0x68 - 0x38];
    u32 f68;
} UnkStruct_027e011c_02031d88;

typedef struct {
    u8 pad0[8];
    fx32 f8;
} UnkCam_02031d88;

extern u8 *gRenderList;
extern UnkStruct_027e011c_02031d88 data_027e011c;
extern UnkCam_02031d88 *gDisplay;
extern s16 FX_SinCosTable_[];
extern u8 data_027e00a4[];

void MTX_PerspectiveW(fx32, fx32, fx32, fx32, fx32, fx32, void *);

#pragma thumb on
BOOL Race_BeginSkydomeDraw(void)
{
    Vec_02031d88 *v = (Vec_02031d88 *)(gRenderList + 0x2038);
    u16 idx;
    s32 x, y, z;
    x = v->x;
    y = v->y;
    z = v->z;
    data_027e011c.f2c = x >> 3;
    data_027e011c.f30 = y >> 3;
    data_027e011c.f34 = z >> 3;
    idx = (u16)(((s64)gDisplay->f8 * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
    MTX_PerspectiveW(FX_SinCosTable_[(idx >> 4) * 2], FX_SinCosTable_[(idx >> 4) * 2 + 1], 0x1555, 1, 0x1964000, 0x800, data_027e00a4);
    data_027e011c.f68 |= 1;
    return TRUE;
}
#pragma thumb reset
