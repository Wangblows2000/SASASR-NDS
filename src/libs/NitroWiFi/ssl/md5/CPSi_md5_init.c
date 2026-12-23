/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MI_CpuFill8();

void CPSi_md5_init(u8 *p0) {
    MI_CpuFill8(p0, 0, 0x58);
    *(u32 *)p0 = 0x67452301;
    *(u32 *)((u8 *)p0 + 0x4) = 0xefcdab89;
    *(u32 *)((u8 *)p0 + 0x8) = 0x98badcfe;
    *(u32 *)((u8 *)p0 + 0xc) = 0x10325476;
}

#pragma thumb reset
