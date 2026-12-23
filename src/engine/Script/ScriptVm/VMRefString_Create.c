/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 strlen();
s32 VMRefString_CreateWithLength();

void VMRefString_Create(s32 p0) {
    s32 t0 = strlen();
    VMRefString_CreateWithLength(p0, t0);
}

#pragma thumb reset
