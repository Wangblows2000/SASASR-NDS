/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FreeElement_darray();
s32 SetElement_darray();

void ArrayReplaceAt(s32 p0, s32 p1, s32 p2) {
    FreeElement_darray(p0, p2);
    SetElement_darray(p0, p1, p2);
}

#pragma thumb reset
