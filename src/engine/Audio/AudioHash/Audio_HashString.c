/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Audio_HashStringHook();

void Audio_HashString(void) {
    Audio_HashStringHook();
}

#pragma thumb reset
