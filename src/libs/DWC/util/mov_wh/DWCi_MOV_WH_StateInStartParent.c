/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_mov_wh[];
void DWCi_MOV_WH_StateOutStartParent();
s32 WM_StartParent();
s32 DWCi_MOV_WH_SetError();

s32 DWCi_MOV_WH_StateInStartParent(void) {
    if ((u32)(*(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x40) - 0x4) <= (u32)2) {
        return 1;
    }
    s32 t0 = WM_StartParent((u32)DWCi_MOV_WH_StateOutStartParent);
    if (t0 != 2) {
        DWCi_MOV_WH_SetError();
        return 0;
    }
    *(u16 *)(*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x50) = 0;
    *(u16 *)(*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x52) = 1;
    return 1;
}

#pragma thumb reset
