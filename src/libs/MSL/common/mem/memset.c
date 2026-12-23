/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 __fill_mem();

s32 memset(s32 p0) {
    __fill_mem();
    return (s32)p0;
}

#pragma thumb reset
