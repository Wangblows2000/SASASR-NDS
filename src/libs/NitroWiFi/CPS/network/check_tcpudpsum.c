/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 calc_checksum_do();

s32 check_tcpudpsum(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = calc_checksum_do(p0, p1, p3);
    s32 t1 = calc_checksum_do(((u8 *)p2 + 0xc), 8, t0);
    s32 v2 = (t1 + (s32)p1);
    if ((0x10000 & (t1 + (s32)p1)) != 0) {
        v2 = ((u32)((v2 + 0x1) << 0x10) >> 0x10);
    }
    if (v2 != 0xffff) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
