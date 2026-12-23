/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_g2d_CellTransferManager[];

s32 NNSi_G2dGetCellTransferState(s32 p0) {
    return (*(u32 *)((u8 *)sState_g2d_CellTransferManager + 0x8) + ((s32)p0 * 0x30));
}

#pragma thumb reset
