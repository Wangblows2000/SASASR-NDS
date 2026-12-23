/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FreeElement_darray();
s32 ArrayRemoveAt();

void ArrayDeleteAt(s32 p0, s32 p1) {
    FreeElement_darray();
    ArrayRemoveAt(p0, p1);
}

#pragma thumb reset
