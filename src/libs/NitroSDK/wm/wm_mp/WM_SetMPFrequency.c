#include <nitro/types.h>

typedef struct {
    u32 mask;
    u16 f4;
    u16 f6;
    u8 _8[0x1c - 8];
} UnkParam_020df170;

void MIi_CpuClear32(u32 data, void *dst, u32 size);
s32 WM_SetMPParameter(void *cb, const void *param);

#pragma thumb on
s32 WM_SetMPFrequency(void *cb, u16 a) {
    UnkParam_020df170 p;

    MIi_CpuClear32(0, &p, 0x1c);
    p.mask = 3;
    p.f4 = a;
    p.f6 = a;
    return WM_SetMPParameter(cb, &p);
}
#pragma thumb reset
