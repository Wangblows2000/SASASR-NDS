/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_mov_wh[];

s32 DWCi_MOV_WH_GetSystemState(void) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x40);
}

#pragma thumb reset
