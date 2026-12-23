/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_mov_wh[];
s32 OS_Terminate();
s32 DWCi_MOV_WH_ChangeSysState();
void DWCi_MOV_WH_StateOutEnd();
s32 WM_End();

s32 DWCi_MOV_WH_End(void) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x40);
    if (t0 != 1) {
        OS_Terminate(t0);
    }
    DWCi_MOV_WH_ChangeSysState(3);
    s32 t1 = WM_End((u32)DWCi_MOV_WH_StateOutEnd);
    if (t1 != 2) {
        DWCi_MOV_WH_ChangeSysState(9);
        return 0;
    }
    return 1;
}

#pragma thumb reset
