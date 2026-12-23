/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_MOV_WH_ChangeSysState();
s32 DWCi_MOV_WH_SetError();

void DWCi_MOV_WH_StateOutReset(u8 *p0) {
    if (*(u16 *)((u8 *)p0 + 0x2) != 0) {
        DWCi_MOV_WH_ChangeSysState(9);
        DWCi_MOV_WH_SetError(*(u16 *)((u8 *)p0 + 0x2));
        return;
    }
    DWCi_MOV_WH_ChangeSysState(1);
}

#pragma thumb reset
