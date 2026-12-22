#include <nitro/types.h>

typedef struct { s32 x; s32 y; s32 z; } VecFx32_020eaf50;
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; } UnkStruct_020eaf50;

extern s32 data_02105d50[];
extern s32 data_02105dd0[];
extern UnkStruct_020eaf50 data_02106130[20];
extern VecFx32_020eaf50 data_02114dc0;
extern VecFx32_020eaf50 data_02114dcc;
extern VecFx32_020eaf50 data_02114dd8;
extern VecFx32_020eaf50 data_02114de4;
extern VecFx32_020eaf50 data_02114df0;
extern VecFx32_020eaf50 data_02114dfc;
extern VecFx32_020eaf50 data_02114e08;
extern VecFx32_020eaf50 data_02114e14;
extern VecFx32_020eaf50 data_02114e20;
extern VecFx32_020eaf50 data_02114e2c;
extern VecFx32_020eaf50 data_02114e38;
extern VecFx32_020eaf50 data_02114e44;
extern VecFx32_020eaf50 data_02114e50;
extern VecFx32_020eaf50 data_02114e5c;
extern VecFx32_020eaf50 data_02114e68;
extern VecFx32_020eaf50 data_02114e74;
extern VecFx32_020eaf50 data_02114e80;
extern VecFx32_020eaf50 data_02114e8c;
extern VecFx32_020eaf50 data_02114e98;
extern VecFx32_020eaf50 data_02114ea4;

fx32 func_020ce1a4(fx32 a, fx32 b);
fx32 func_020cd8e8(fx32 a, fx32 b);

static inline void VecSet(VecFx32_020eaf50 *v, fx32 x, fx32 y, fx32 z)
{
    s32 *p = (s32 *)v;
    p[0] = x;
    p[1] = y;
    p[2] = z;
}

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020eaf50(void)
{
    data_02105dd0[0x54 / 4] = 0x3244;
    data_02105d50[0x3c / 4] = func_020cd8e8(func_020ce1a4(0x3244, data_02105d50[0x38 / 4]), data_02105dd0[0x38 / 4]);
    data_02106130[0].f4 = 0;
    data_02106130[0].f8 = 0;
    data_02106130[1].f4 = 0;
    data_02106130[1].f8 = 0;
    data_02106130[2].f4 = 0;
    data_02106130[2].f8 = 0;
    data_02106130[3].f4 = 0;
    data_02106130[3].f8 = 0;
    data_02106130[4].f4 = 0;
    data_02106130[4].f8 = 0;
    data_02106130[5].f4 = 0;
    data_02106130[5].f8 = 0;
    data_02106130[6].f4 = 0;
    data_02106130[6].f8 = 0;
    data_02106130[7].f4 = 0;
    data_02106130[7].f8 = 0;
    data_02106130[8].f4 = 0;
    data_02106130[8].f8 = 0;
    data_02106130[9].f4 = 0;
    data_02106130[9].f8 = 0;
    data_02106130[10].f4 = 0;
    data_02106130[10].f8 = 0;
    data_02106130[11].f4 = 0;
    data_02106130[11].f8 = 0;
    data_02106130[12].f4 = 0;
    data_02106130[12].f8 = 0;
    data_02106130[13].f4 = 0;
    data_02106130[13].f8 = 0;
    data_02106130[14].f4 = 0;
    data_02106130[14].f8 = 0;
    data_02106130[15].f4 = 0;
    data_02106130[15].f8 = 0;
    data_02106130[16].f4 = 0;
    data_02106130[16].f8 = 0;
    data_02106130[17].f4 = 0;
    data_02106130[17].f8 = 0;
    data_02106130[18].f4 = 0;
    data_02106130[18].f8 = 0;
    data_02106130[19].f4 = 0;
    data_02106130[19].f8 = 0;
    data_02114dc0.x = 0x1e19;
    data_02114dc0.y = 0x57cf;
    data_02114dc0.z = -0x16e6f;
    VecSet(&data_02114dcc, 0x9754, 0xa8, -0x168d5);
    VecSet(&data_02114dd8, 0x0, 0x8819, -0x1bdaa);
    VecSet(&data_02114de4, 0x0, 0x830e, -0x190dd);
    VecSet(&data_02114df0, 0x34cd, 0x6c6f, -0xdda2);
    VecSet(&data_02114dfc, -0x6e31, 0x5c5a, -0x7f44);
    VecSet(&data_02114e08, 0x3cd5, 0x444a, -0x10de3);
    VecSet(&data_02114e14, -0x169c, 0xaa46, -0xe85e);
    VecSet(&data_02114e20, 0xfe25, 0xd2a8, -0xce56);
    VecSet(&data_02114e2c, 0x2c35, 0x234c, -0x35d7);
    VecSet(&data_02114e38, 0x5fd3, 0x331f, -0x151e3);
    VecSet(&data_02114e44, 0x31ba, 0x265a, -0x8b75);
    VecSet(&data_02114e50, 0x0, 0x0, -0xc185);
    VecSet(&data_02114e5c, 0xf2e9, 0xf0d1, -0x186dd);
    VecSet(&data_02114e68, 0x5aac, 0xfedd, -0x133e3);
    VecSet(&data_02114e74, 0x8fa2, 0xa3db, -0x20277);
    VecSet(&data_02114e80, 0x79db, 0x14052, -0x2316d);
    VecSet(&data_02114e8c, 0x9cd9, 0x561d, -0x18bb6);
    VecSet(&data_02114e98, 0x0, 0x3a4e, -0x196c1);
    VecSet(&data_02114ea4, 0x22a8, 0x7537, -0x1b396);
}
#pragma thumb reset
#pragma section init end
