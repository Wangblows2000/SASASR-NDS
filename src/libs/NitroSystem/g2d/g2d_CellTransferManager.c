#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_CellTransferManager.h"

#pragma thumb on

s32 NNSi_G2dGetCellTransferState(s32 p0) {
    return (*(u32 *)((u8 *)sState_g2d_CellTransferManager + 0x8) + ((s32)p0 * 0x30));
}

void NNS_G2dSetCellTransferStateRequested(s32 p0, s32 p1, s32 p2) {
    s32 t0 = ((s32 (*)())NNSi_G2dGetCellTransferState)();
    *(u32 *)((u8 *)t0 + 0x24) = -1;
    *(u32 *)((u8 *)t0 + 0x28) = p1;
    *(u32 *)((u8 *)t0 + 0x2c) = p2;
}

#pragma thumb reset

