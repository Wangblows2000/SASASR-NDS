/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_MOV_WH_ChangeSysState();
void DWCi_MOV_WH_StateOutEndChild();
s32 WM_Disconnect();
s32 DWCi_MOV_WH_SetError();
s32 DWCi_MOV_WH_Reset();

s32 DWCi_MOV_WH_StateInEndChild(void) {
    DWCi_MOV_WH_ChangeSysState(3);
    s32 t0 = WM_Disconnect((u32)DWCi_MOV_WH_StateOutEndChild, 0);
    if (t0 != 2) {
        DWCi_MOV_WH_SetError();
        DWCi_MOV_WH_Reset();
        return 0;
    }
    return 1;
}

#pragma thumb reset
