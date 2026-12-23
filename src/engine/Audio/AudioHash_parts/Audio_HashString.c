#include <nitro/types.h>
#include "engine/Audio/AudioHash.h"
#include "engine/Audio/AudioPlatformHooks.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 Audio_HashString(const char *name) {
    return Audio_HashStringHook((s32)name);
}

#pragma thumb reset
