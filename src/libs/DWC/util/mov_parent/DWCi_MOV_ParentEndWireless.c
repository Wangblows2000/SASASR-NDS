/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_MOV_WH_GetSystemState();
s32 DWCi_MOV_WH_End();
extern u8 sWork_mov_parent[];

s32 DWCi_MOV_ParentEndWireless(void) {
    s32 t0 = DWCi_MOV_WH_GetSystemState();
    if (t0 == 1) {
        DWCi_MOV_WH_End();
        *(u8 *)((u8 *)*(u32 *)sWork_mov_parent + 0xa90) = 1;
        return 1;
    }
    return 0;
}

#pragma thumb reset
