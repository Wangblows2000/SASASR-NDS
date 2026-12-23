/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_MOV_MBP_ChangeState();
s32 MB_StartParentFromIdle();
s32 DWCi_MOV_MBP_RegistFile();
s32 OS_Terminate();

void DWCi_MOV_MBP_Start(s32 p0, s32 p1) {
    DWCi_MOV_MBP_ChangeState(2);
    s32 t0 = MB_StartParentFromIdle(p1);
    if (t0 != 0) {
        DWCi_MOV_MBP_ChangeState(7);
        return;
    }
    s32 t1 = DWCi_MOV_MBP_RegistFile(p0);
    if (t1 == 0) {
        OS_Terminate();
    }
}

#pragma thumb reset
