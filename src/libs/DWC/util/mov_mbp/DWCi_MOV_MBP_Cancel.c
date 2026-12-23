/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_MOV_MBP_ChangeState();
s32 MB_EndToIdle();

void DWCi_MOV_MBP_Cancel(void) {
    DWCi_MOV_MBP_ChangeState(6);
    MB_EndToIdle();
}

#pragma thumb reset
