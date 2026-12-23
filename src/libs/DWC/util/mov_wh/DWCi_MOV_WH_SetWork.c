/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_mov_wh[];

void DWCi_MOV_WH_SetWork(u8 *p0) {
    *(u32 *)((u8 *)sState_mov_wh + 0x4) = p0;
    *(u32 *)((u8 *)p0 + 0x40) = 0;
    *(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x13a8) = 0;
    *(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x13ac) = 0;
    *(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x13b0) = 0;
}

#pragma thumb reset
