/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 STD_GetStringLength();
s32 STD_CopyString();

s32 STD_ConcatenateString(s32 p0, s32 p1) {
    s32 t0 = STD_GetStringLength();
    STD_CopyString(((s32)p0 + t0), p1);
    return (s32)p0;
}

#pragma thumb reset
