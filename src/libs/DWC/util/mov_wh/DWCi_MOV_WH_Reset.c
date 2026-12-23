/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_MOV_WH_StateInReset();
s32 DWCi_MOV_WH_ChangeSysState();

void DWCi_MOV_WH_Reset(void) {
    s32 t0 = DWCi_MOV_WH_StateInReset();
    if (t0 == 0) {
        DWCi_MOV_WH_ChangeSysState(0xa);
    }
}

#pragma thumb reset
