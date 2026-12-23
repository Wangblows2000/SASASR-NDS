/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 AudioXmlParser_GetElementName(s32 p0, s32 p1) {
    if ((s32)p1 > 0) {
        return 0;
    }
    return ((s32)((u8 *)p0 + 0x8c) + (((*(u32 *)((u8 *)p0 + 0x84) + (s32)p1) - 0x1) << 7));
}

#pragma thumb reset
