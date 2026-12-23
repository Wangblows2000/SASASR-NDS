#include <nitro/types.h>
#include "engine/Audio/AudioHash.h"
#include "engine/Audio/AudioPlatformHooks.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void Audio_HashString(void) {
    ((s32 (*)())Audio_HashStringHook)();
}

#pragma thumb reset
