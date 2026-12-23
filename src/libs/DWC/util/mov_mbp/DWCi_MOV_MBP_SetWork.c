/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_mov_mbp[];
s32 DWCi_MOV_WH_SetWork();

void DWCi_MOV_MBP_SetWork(s32 p0) {
    *(u32 *)sWork_mov_mbp = p0;
    DWCi_MOV_WH_SetWork(((u8 *)p0 + 0x1b160));
    *(u32 *)((u8 *)*(u32 *)sWork_mov_mbp + 0x1b140) = 0;
    *(u32 *)((u8 *)*(u32 *)sWork_mov_mbp + 0x1b144) = 0;
}

#pragma thumb reset
