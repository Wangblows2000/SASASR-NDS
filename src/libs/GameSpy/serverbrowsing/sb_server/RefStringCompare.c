/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 stricmp();

void RefStringCompare(u8 *p0, u8 *p1) {
    stricmp(*(u32 *)p0, *(u32 *)p1);
}

#pragma thumb reset
