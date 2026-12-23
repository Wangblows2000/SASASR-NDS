#include <nitro/types.h>
#include "engine/Audio/AudioPlatformHooks.h"
#include "engine/Audio/AudioUtil.h"
#include "engine/Core/Lookup2Hash.h"
#include "libs/MSL/common/string.h"

#pragma thumb on

s32 AudioFile_ResolvePath(s32 p0, s32 p1, s32 p2, s32 p3) {
    ((s32 (*)())AudioUtil_StrCpy)(p3, p0);
    return 0;
}

void Audio_HashStringHook(s32 p0) {
    s32 t0 = ((s32 (*)())strlen)();
    Hash_Lookup2((const u8 *)p0, t0, 0x4c11db7);
}

#pragma thumb reset

