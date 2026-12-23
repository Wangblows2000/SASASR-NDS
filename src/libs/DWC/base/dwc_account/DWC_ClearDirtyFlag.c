/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_Acc_ClearDirty();

void DWC_ClearDirtyFlag(void) {
    DWCi_Acc_ClearDirty();
}

#pragma thumb reset
