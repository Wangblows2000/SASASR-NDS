/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetGameCode();
s32 DWCi_Acc_CreateUserData();

void DWC_CreateUserData(s32 p0) {
    s32 t0 = DWCi_GetGameCode();
    DWCi_Acc_CreateUserData(p0, t0);
}

#pragma thumb reset
