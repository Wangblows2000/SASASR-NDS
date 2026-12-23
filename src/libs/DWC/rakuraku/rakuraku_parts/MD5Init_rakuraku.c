#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void MD5Init_rakuraku(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x14) = 0;
    *(u32 *)((u8 *)p0 + 0x10) = 0;
    *(u32 *)p0 = 0x67452301;
    *(u32 *)((u8 *)p0 + 0x4) = 0xefcdab89;
    *(u32 *)((u8 *)p0 + 0x8) = 0x98badcfe;
    *(u32 *)((u8 *)p0 + 0xc) = 0x10325476;
}

#pragma thumb reset
