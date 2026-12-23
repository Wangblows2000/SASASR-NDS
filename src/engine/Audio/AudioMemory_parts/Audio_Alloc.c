#include <nitro/types.h>
#include "engine/Audio/AudioMemory.h"
#include "engine/Audio/STAudio.h"
#include "engine/Audio/iSAudioHeap.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void *_Znam(u32 size);

void *Audio_Alloc(s32 p0, s32 p1, s32 p2) {
    s32 t0 = *(u8 *)((u8 *)&gAudioHeapMan);
    if (t0 == 0) {
        return _Znam(((s32)p0 * (s32)p1));
    }
    if ((s32)p2 == 0) {
        return (void *)iSAudioHeapMan_AllocData(((s32)p0 * (s32)p1), 4);
    }
    return (void *)iSAudioHeapMan_AllocSram(((s32)p0 * (s32)p1), *(u16 *)((u8 *)&gAudioSramAlign));
}

#pragma thumb reset
