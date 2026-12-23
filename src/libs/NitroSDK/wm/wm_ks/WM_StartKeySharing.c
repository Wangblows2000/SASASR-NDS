/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WM_StartDataSharing();

void WM_StartKeySharing(s32 p0, s32 p1) {
    WM_StartDataSharing(p0, p1, 0xffff, 2, 1);
}

#pragma thumb reset
