/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_MOV_WH_ChangeSysState();
s32 OS_Terminate();

void DWCi_MOV_WH_IndicateHandler(u8 *p0) {
    if (*(u16 *)((u8 *)p0 + 0x2) == 8) {
        DWCi_MOV_WH_ChangeSysState(9);
        OS_Terminate();
    }
}

#pragma thumb reset
