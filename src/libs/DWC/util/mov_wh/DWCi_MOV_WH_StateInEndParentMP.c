/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_MOV_WH_ChangeSysState();
void DWCi_MOV_WH_StateOutEndParentMP();
s32 WM_EndMP();
s32 DWCi_MOV_WH_SetError();

s32 DWCi_MOV_WH_StateInEndParentMP(void) {
    DWCi_MOV_WH_ChangeSysState(3);
    s32 t0 = WM_EndMP((u32)DWCi_MOV_WH_StateOutEndParentMP);
    if (t0 != 2) {
        DWCi_MOV_WH_SetError();
        return 0;
    }
    return 1;
}

#pragma thumb reset
