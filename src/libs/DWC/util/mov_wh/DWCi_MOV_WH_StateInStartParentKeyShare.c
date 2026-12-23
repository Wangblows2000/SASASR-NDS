/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_MOV_WH_ChangeSysState();
extern u8 sState_mov_wh[];
s32 WM_StartKeySharing();
s32 DWCi_MOV_WH_SetError();

s32 DWCi_MOV_WH_StateInStartParentKeyShare(void) {
    DWCi_MOV_WH_ChangeSysState(6);
    s32 t0 = WM_StartKeySharing((*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x1e00), 0xd);
    if (t0 != 2) {
        DWCi_MOV_WH_SetError();
        return 0;
    }
    return 1;
}

#pragma thumb reset
