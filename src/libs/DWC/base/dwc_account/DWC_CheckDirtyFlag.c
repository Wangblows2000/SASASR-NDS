/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_Acc_IsDirty();

void DWC_CheckDirtyFlag(void) {
    DWCi_Acc_IsDirty();
}

#pragma thumb reset
