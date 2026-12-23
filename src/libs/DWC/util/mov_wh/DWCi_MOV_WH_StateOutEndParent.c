/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_MOV_WH_SetError();
s32 DWCi_MOV_WH_ChangeSysState();

void DWCi_MOV_WH_StateOutEndParent(u8 *p0) {
    s32 t0 = *(u16 *)((u8 *)p0 + 0x2);
    if (t0 != 0) {
        DWCi_MOV_WH_SetError(t0);
        return;
    }
    DWCi_MOV_WH_ChangeSysState(1);
}

#pragma thumb reset
