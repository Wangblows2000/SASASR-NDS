/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sAossDriver[];

void AOSS_Alloc(s32 p0) {
    ((s32 (*)())*(u32 *)sAossDriver)(p0, *(u32 *)sAossDriver);
}

#pragma thumb reset
