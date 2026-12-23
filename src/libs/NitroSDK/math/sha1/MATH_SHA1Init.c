/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void MATH_SHA1Init(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x58) = 0;
    *(u32 *)((u8 *)p0 + 0x5c) = 0;
    *(u32 *)((u8 *)p0 + 0x54) = 0;
    *(u32 *)p0 = 0x67452301;
    *(u32 *)((u8 *)p0 + 0x4) = 0xefcdab89;
    *(u32 *)((u8 *)p0 + 0x8) = 0x98badcfe;
    *(u32 *)((u8 *)p0 + 0xc) = 0x10325476;
    *(u32 *)((u8 *)p0 + 0x10) = 0xc3d2e1f0;
}

#pragma thumb reset
