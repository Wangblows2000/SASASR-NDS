/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sPieceWork_mb_rw[];
s32 MI_CpuFill8();

void MBi_ClearParentPieceBuffer(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)sPieceWork_mb_rw + 0x4);
    if (t0 != 0) {
        MI_CpuFill8((t0 + ((s32)((u8 *)p0 + -0x1) << 5)), 0, 0x1e);
        *(u32 *)((u8 *)(*(u32 *)((u8 *)sPieceWork_mb_rw + 0x4) + ((s32)((u8 *)p0 + -0x1) << 2)) + 0x1e0) = 0;
    }
}

#pragma thumb reset
