#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_NCG_load.h"
#include "libs/NitroSystem/g2d/g2d_Load.h"

#pragma thumb on

s32 NNS_G2dGetUnpackedCharacterData(s32 p0, u8 *p1) {
    s32 t0 = (s32)NNS_G2dFindBinaryBlock((NNSG2dBinaryFileHeader *)p0, 0x43484152);
    if (t0 != 0) {
        NNS_G2dUnpackNCG((u8 *)(t0 + 0x8));
        *(u32 *)p1 = (t0 + 0x8);
        return 1;
    }
    *(u32 *)p1 = 0;
    return 0;
}

void NNS_G2dUnpackNCG(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x14) = (*(u32 *)((u8 *)p0 + 0x14) + (s32)p0);
}

s32 NNS_G2dGetUnpackedBGCharacterData(s32 p0, u8 *p1) {
    s32 t0 = (s32)NNS_G2dFindBinaryBlock((NNSG2dBinaryFileHeader *)p0, 0x43484152);
    if (t0 != 0) {
        NNS_G2dUnpackBGNCG((u8 *)(t0 + 0x8));
        *(u32 *)p1 = (t0 + 0x8);
        return 1;
    }
    *(u32 *)p1 = 0;
    return 0;
}

void NNS_G2dUnpackBGNCG(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x14) = (*(u32 *)((u8 *)p0 + 0x14) + (s32)p0);
}

#pragma thumb reset

