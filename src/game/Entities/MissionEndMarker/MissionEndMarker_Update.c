#include <nitro/types.h>
typedef struct { fx32 x, y, z; } VecFx32;
typedef struct {
    u8 pad0[0x34];
    VecFx32 scale;
    u8 pad40[0x64 - 0x40];
    u16 h64;
} UnkStruct_020185b4;
extern s16 FX_SinCosTable_[];
fx32 FX_Mul(fx32 a, fx32 b);

#pragma thumb on
void MissionEndMarker_Update(UnkStruct_020185b4 *p) {
    volatile VecFx32 v;
    fx32 s;
    p->h64 += 500;
    s = FX_Mul(FX_SinCosTable_[((u16)(p->h64 << 1) >> 4) * 2] + 0x1000, 0xc00) + 0x3800;
    v.x = s;
    v.y = s;
    v.z = s;
    p->scale.x = s;
    p->scale.y = s;
    p->scale.z = s;
}
#pragma thumb reset
