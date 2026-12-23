/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_MOV_WH_ChangeSysState();
extern u8 sState_mov_wh[];
void DWCi_MOV_WH_StateOutInitialize();
s32 WM_Initialize();
s32 DWCi_MOV_WH_SetError();

s32 DWCi_MOV_WH_StateInInitialize(void) {
    DWCi_MOV_WH_ChangeSysState(3);
    s32 t0 = WM_Initialize((*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x80), (u32)DWCi_MOV_WH_StateOutInitialize, 2);
    if (t0 != 2) {
        DWCi_MOV_WH_SetError();
        DWCi_MOV_WH_ChangeSysState(0xa);
        return 0;
    }
    return 1;
}

#pragma thumb reset
