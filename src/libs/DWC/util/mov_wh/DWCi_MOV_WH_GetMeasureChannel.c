/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_mov_wh[];
s32 OS_Terminate();
s32 DWCi_MOV_WH_ChangeSysState();
s32 DWCi_MOV_WH_SelectChannel();
extern u8 data_0210e894[];

s32 DWCi_MOV_WH_GetMeasureChannel(void) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x40);
    if (t0 != 7) {
        OS_Terminate(t0);
    }
    DWCi_MOV_WH_ChangeSysState(1);
    s32 t1 = DWCi_MOV_WH_SelectChannel(*(u16 *)(*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x60));
    *(u16 *)(*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x5c) = t1;
    s32 t2 = *(u32 *)sState_mov_wh;
    if (t2 != 0) {
        ((s32 (*)())t2)(0x8000000, data_0210e894, *(u16 *)(*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x5c), t2);
    }
    return *(u16 *)(*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x5c);
}

#pragma thumb reset
