/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sPieceWork_mb_rw[];
s32 MI_CpuFill8();

void MBi_SetParentPieceBuffer(s32 p0) {
    *(u32 *)((u8 *)sPieceWork_mb_rw + 0x4) = p0;
    MI_CpuFill8(p0, 0, 0x21c);
}

#pragma thumb reset
