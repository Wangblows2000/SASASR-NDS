#include <nitro/types.h>
#include "engine/Audio/AudioPlatformHooks.h"
#include "engine/Audio/AudioUtil.h"
#include "engine/Core/Lookup2Hash.h"
#include "libs/MSL/common/string.h"

#pragma thumb on

s32 AudioFile_ResolvePath(s32 p0, s32 p1, s32 p2, s32 p3) {
    AudioUtil_StrCpy((char *)p3, (const char *)p0);
    return 0;
}

s32 Audio_HashStringHook(s32 p0) {
    s32 t0 = strlen((const char *)p0);
    return Hash_Lookup2((const u8 *)p0, t0, 0x4c11db7);
}

#pragma thumb reset

