/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 calc_checksum_do();
s32 invert_checksum();

void calc_checksum(s32 p0, s32 p1) {
    s32 t0 = calc_checksum_do(p0, p1, 0);
    invert_checksum(((u32)(t0 << 0x10) >> 0x10));
}

#pragma thumb reset
