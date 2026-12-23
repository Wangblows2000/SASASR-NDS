/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211395d[];
s32 CPSi_sha1_calc();
s32 char_from_long_sha1();

void CPSi_sha1_result_prng(s32 p0, s32 p1) {
    CPSi_sha1_calc(p0, data_0211395d, 0x2c);
    char_from_long_sha1(p1, p0, 0x14);
}

#pragma thumb reset
