#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_PaletteTable.h"

#pragma thumb on
void NNS_G2dInitializePaletteTable(u16 *p) {
    u16 i;
    for (i = 0; i < 16; i++) p[i] = i;
}

void NNS_G2dSetPaletteTableValue(s32 p0, s32 p1, s32 p2) {
    *(u16 *)((u8 *)p0 + ((s32)p1 << 1)) = p2;
}

s32 NNS_G2dGetPaletteTableValue(s32 p0, s32 p1) {
    return *(u16 *)((u8 *)p0 + ((s32)p1 << 1));
}

#pragma thumb reset

