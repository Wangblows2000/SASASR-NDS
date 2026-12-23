/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 AudioUtil_StrCpy();

s32 AudioFile_ResolvePath(s32 p0, s32 p1, s32 p2, s32 p3) {
    AudioUtil_StrCpy(p3, p0);
    return 0;
}

#pragma thumb reset
