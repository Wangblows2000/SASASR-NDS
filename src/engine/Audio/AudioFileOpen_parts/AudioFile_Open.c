#include <nitro/types.h>
#include "engine/Audio/AudioFileOpen.h"
#include "engine/Audio/AudioFile.h"
#include "engine/Audio/AudioPlatformHooks.h"
#include "engine/Audio/AudioUtil.h"

#pragma thumb on

s32 AudioFile_Open(AudioFile *o, s32 id, s32 a, s32 b, u8 d) {
    char buf[0x80];
    if (id == 0) {
        return 1;
    }
    AudioUtil_SNPrintf(buf, 0x80, data_02109094, gAudioRootPath, id);
    if (((s32 (*)(char *, s32 *, s32 *, u8 *, s32, s32 *, s32 *))AudioFile_ResolvePath)(buf, &o->size, &o->unk_2c, &o->path[0], 0x80, (s32 *)&o->file, &o->unk_4) == 1) {
        o->size = 0;
        o->unk_2c = 0;
        o->path[0] = 0;
        return 1;
    }
    return ((s32 (*)(AudioFile *, u8 *, s32, s32, u8))AudioFile_OpenPath)(o, &o->path[0], a, b, d);
}

#pragma thumb reset
