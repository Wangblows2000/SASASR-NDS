/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_mov_wh[];

void DWCi_MOV_WH_SetJudgeAcceptFunc(s32 p0) {
    *(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x4c) = p0;
}

#pragma thumb reset
