/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 AudioUtil_StrCmp();

s32 AudioXmlParser_IsAttribute(s32 p0, s32 p1) {
    s32 t0 = AudioUtil_StrCmp(p1, ((u8 *)p0 + 0x6bc), p0);
    if (t0 == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
