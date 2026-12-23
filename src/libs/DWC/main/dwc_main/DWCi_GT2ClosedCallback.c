/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_ProcessConnectionClosed();

void DWCi_GT2ClosedCallback(s32 p0, s32 p1) {
    DWCi_ProcessConnectionClosed(p0, p1, 0, 0xff);
}

#pragma thumb reset
