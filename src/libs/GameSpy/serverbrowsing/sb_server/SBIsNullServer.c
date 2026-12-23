/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTokenPos_sb_server[];

s32 SBIsNullServer(s32 p0) {
    if ((s32)p0 == *(u32 *)((u8 *)sTokenPos_sb_server + 0x8)) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
