/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FrontEndCamera_LookAt();

void FrontEndScene_MoveCameraTarget(s32 p0, s32 p1, s32 p2) {
    FrontEndCamera_LookAt(((u8 *)p0 + 0x1a0), p1, p2);
}

#pragma thumb reset
