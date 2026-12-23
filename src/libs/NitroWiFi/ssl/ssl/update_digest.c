/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CPSi_sha1_calc();
s32 CPSi_md5_calc();

void update_digest(s32 p0, s32 p1, s32 p2) {
    CPSi_sha1_calc(((u8 *)p0 + 0x2ec));
    CPSi_md5_calc(((u8 *)p0 + 0x3a4), p1, p2);
}

#pragma thumb reset
