/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_RequestSuspendMatchAsync();

void DWC_RequestSuspendMatchAsync(void) {
    DWCi_RequestSuspendMatchAsync();
}

#pragma thumb reset
