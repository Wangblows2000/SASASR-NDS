/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_MOV_WH_ChangeSysState();

void DWCi_MOV_WH_StateOutEnd(u8 *p0) {
    if (*(u16 *)((u8 *)p0 + 0x2) != 0) {
        DWCi_MOV_WH_ChangeSysState(0xa);
        return;
    }
    DWCi_MOV_WH_ChangeSysState(0);
}

#pragma thumb reset
