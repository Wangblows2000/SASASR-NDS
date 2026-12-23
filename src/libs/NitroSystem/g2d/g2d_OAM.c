#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_OAM.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#ifdef PLATFORM_DC
#include "dc_vram.h"
#else
#define DC_VRAM_RANGE(addr, size) ((void *)(addr))
#endif

#pragma thumb on

void CpuLoadOAMSub_(s32 p0, s32 p1, s32 p2) {
    MIi_CpuCopy16((const void *)p0, DC_VRAM_RANGE((u8 *)p1 + 0x7000400, p2), p2);
}

void CpuLoadOAMMain_(s32 p0, s32 p1, s32 p2) {
    MIi_CpuCopy16((const void *)p0, DC_VRAM_RANGE((u8 *)p1 + 0x7000000, p2), p2);
}

void NNS_G2dInitOamManagerModule(void) {
    MIi_CpuClear16(0xc0, data_0212427c, 0x400);
    MIi_CpuClear16(0xc0, data_021247bc, 0x400);
    MIi_CpuClear16(0xc0, data_02124cfc, 0x400);
    MIi_CpuClear16(0xffff, oamCache_, 0x100);
    MIi_CpuClear16(0xffff, data_021246bc, 0x100);
    MIi_CpuClear16(0xffff, data_02124bfc, 0x100);
    MIi_CpuClear16(0xffff, data_0212467c, 0x40);
    MIi_CpuClear16(0xffff, data_02124bbc, 0x40);
    MIi_CpuClear16(0xffff, data_021250fc, 0x40);
}

#pragma thumb reset

