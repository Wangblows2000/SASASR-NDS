/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ArrayInsertAt();

void ArrayAppend(u8 *p0, s32 p1) {
    if ((s32)p0 != 0) {
        ArrayInsertAt(p0, p1, *(u32 *)p0);
    }
}

#pragma thumb reset
