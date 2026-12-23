/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_G2dGetCellDataByIdx();
s32 NNS_G2dDrawCell();

void Sprite_DrawCell(u8 *p0) {
    NNS_G2dGetCellDataByIdx(*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x4) + 0x10), ((u32)(*(u32 *)((u8 *)p0 + 0x30) << 0x10) >> 0x10));
    NNS_G2dDrawCell();
}

#pragma thumb reset
