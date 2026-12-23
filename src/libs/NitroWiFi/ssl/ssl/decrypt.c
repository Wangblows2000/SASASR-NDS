/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CPSi_rc4_crypt();

s32 decrypt(s32 p0, s32 p1, s32 p2) {
    CPSi_rc4_crypt(((u8 *)p0 + 0x1e0), p1, p2, 0x1e0);
    return (s32)p2;
}

#pragma thumb reset
