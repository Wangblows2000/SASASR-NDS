/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilConfig_HexCharToValue(s32 p0) {
    if ((u32)(s32)p0 <= (u32)0x39) {
        return (s32)((u8 *)p0 + -0x30);
    }
    if ((u32)(s32)p0 <= (u32)0x46) {
        return (s32)((u8 *)p0 + -0x37);
    }
    return (s32)((u8 *)p0 + -0x57);
}

#pragma thumb reset
