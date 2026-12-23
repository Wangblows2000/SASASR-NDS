/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 strlen();
s32 Hash_Lookup2();

void Audio_HashStringHook(s32 p0) {
    s32 t0 = strlen();
    Hash_Lookup2(p0, t0, 0x4c11db7);
}

#pragma thumb reset
