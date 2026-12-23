#include <nitro/types.h>

extern s16 FX_SinCosTable_[];

#pragma thumb on
void Fx_Sin_Camera(s32 *out, const s32 *ang)
{
    u16 idx = (u16)(((s64)*ang * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
    *out = FX_SinCosTable_[(idx >> 4) * 2];
}
#pragma thumb reset
