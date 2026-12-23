/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WM_EndDataSharing();

void WM_EndKeySharing(void) {
    WM_EndDataSharing();
}

#pragma thumb reset
