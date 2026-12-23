/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_IsSendableReliable();

void DWC_IsSendableReliable(s32 p0) {
    DWCi_IsSendableReliable(p0, 1);
}

#pragma thumb reset
