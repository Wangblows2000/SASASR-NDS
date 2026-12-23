/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sNext_rand[];

void srand(s32 p0) {
    *(u32 *)sNext_rand = p0;
}

#pragma thumb reset
