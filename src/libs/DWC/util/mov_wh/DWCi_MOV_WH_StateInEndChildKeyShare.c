/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_mov_wh[];
s32 DWCi_MOV_WH_ChangeSysState();
s32 WM_EndKeySharing();
s32 DWCi_MOV_WH_SetError();

s32 DWCi_MOV_WH_StateInEndChildKeyShare(void) {
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x40) != 6) {
        return 0;
    }
    DWCi_MOV_WH_ChangeSysState(3);
    s32 t0 = WM_EndKeySharing((*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x1e00), *(u32 *)((u8 *)sState_mov_wh + 0x4));
    if (t0 != 2) {
        DWCi_MOV_WH_SetError();
        return 0;
    }
    return 1;
}

#pragma thumb reset
