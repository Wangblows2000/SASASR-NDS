/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ResultList_GetCount(u8 *p0) {
    return *(u32 *)p0;
}

#pragma thumb reset
