/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209d9ac(u8 *p0) {
    if ((s32)p0 == 0) {
        return 1;
    }
    *(u32 *)p0 = 0x67452301;
    *(u32 *)((u8 *)p0 + 0x14) = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0xefcdab89;
    *(u32 *)((u8 *)p0 + 0x18) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0x98badcfe;
    *(u16 *)((u8 *)p0 + 0x1c) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0x10325476;
    *(u32 *)((u8 *)p0 + 0x60) = 0;
    *(u32 *)((u8 *)p0 + 0x10) = 0xc3d2e1f0;
    *(u32 *)((u8 *)p0 + 0x64) = 0;
    return 0;
}

#pragma thumb reset
