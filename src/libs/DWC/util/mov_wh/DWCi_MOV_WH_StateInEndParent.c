/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void DWCi_MOV_WH_StateOutEndParent();
s32 WM_EndParent();
s32 DWCi_MOV_WH_SetError();

s32 DWCi_MOV_WH_StateInEndParent(void) {
    s32 t0 = WM_EndParent((u32)DWCi_MOV_WH_StateOutEndParent);
    if (t0 != 2) {
        DWCi_MOV_WH_SetError();
        return 0;
    }
    return 1;
}

#pragma thumb reset
