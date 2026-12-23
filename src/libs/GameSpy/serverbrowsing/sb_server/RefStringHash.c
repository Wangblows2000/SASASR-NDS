/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 StringHash_sb_server();

void RefStringHash(u8 *p0) {
    StringHash_sb_server(*(u32 *)p0);
}

#pragma thumb reset
