/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_mov_wh[];
s32 WM_GetSharedDataAddress();

void DWCi_MOV_WH_GetSharedDataAdr(s32 p0) {
    WM_GetSharedDataAddress((*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x13e0), (*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x1c00), p0);
}

#pragma thumb reset
