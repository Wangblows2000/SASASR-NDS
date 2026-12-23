#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_NCL_load.h"
#include "libs/NitroSystem/g2d/g2d_Load.h"

#pragma thumb on

s32 NNS_G2dGetUnpackedPaletteData(s32 p0, u8 *p1) {
    s32 t0 = (s32)NNS_G2dFindBinaryBlock((NNSG2dBinaryFileHeader *)p0, 0x504c5454);
    if (t0 != 0) {
        NNS_G2dUnpackNCL((u8 *)(t0 + 0x8));
        *(u32 *)p1 = (t0 + 0x8);
        return 1;
    }
    *(u32 *)p1 = 0;
    return 0;
}

s32 NNS_G2dGetUnpackedPaletteCompressInfo(s32 p0, u8 *p1) {
    s32 t0 = (s32)NNS_G2dFindBinaryBlock((NNSG2dBinaryFileHeader *)p0, 0x50434d50);
    if (t0 != 0) {
        NNSi_G2dUnpackNCLCmpInfo((u8 *)(t0 + 0x8));
        *(u32 *)p1 = (t0 + 0x8);
        return 1;
    }
    *(u32 *)p1 = 0;
    return 0;
}

void NNSi_G2dUnpackNCLCmpInfo(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x4) = (*(u32 *)((u8 *)p0 + 0x4) + (s32)p0);
}

void NNS_G2dUnpackNCL(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0xc) = (*(u32 *)((u8 *)p0 + 0xc) + (s32)p0);
}

#pragma thumb reset

