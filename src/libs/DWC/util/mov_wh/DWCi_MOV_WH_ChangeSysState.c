/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_mov_wh[];
extern u8 data_0210e770[];
extern u8 sStateNames_mov_wh[];
extern u8 data_0210e778[];

void DWCi_MOV_WH_ChangeSysState(s32 p0) {
    s32 t0 = *(u32 *)sState_mov_wh;
    if (t0 != 0) {
        ((s32 (*)())t0)(0x8000000, data_0210e770, *(u32 *)((u8 *)sStateNames_mov_wh + (*(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x40) << 2)), t0);
    }
    *(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x40) = p0;
    s32 t1 = *(u32 *)sState_mov_wh;
    if (t1 != 0) {
        ((s32 (*)())t1)(0x8000000, data_0210e778, *(u32 *)((u8 *)sStateNames_mov_wh + (*(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x40) << 2)), t1);
    }
}

#pragma thumb reset
