/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 AudioUtil_StrNCpy();

s32 AudioXmlParser_OnAttributeName(s32 p0, s32 p1) {
    AudioUtil_StrNCpy(((u8 *)p0 + 0x6bc), p1, 0x80);
    return 0;
}

#pragma thumb reset
