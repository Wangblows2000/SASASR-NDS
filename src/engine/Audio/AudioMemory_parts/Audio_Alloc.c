#include <nitro/types.h>
#include "engine/Audio/AudioMemory.h"
#include "engine/Audio/STAudio.h"
#include "engine/Audio/iSAudioHeap.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 _Znam();

void Audio_Alloc(s32 p0, s32 p1, s32 p2) {
    s32 t0 = *(u8 *)((u8 *)&gAudioHeapMan);
    if (t0 == 0) {
        _Znam(((s32)p0 * (s32)p1), ((s32)p0 * (s32)p1), p2, t0);
        return;
    }
    if ((s32)p2 == 0) {
        iSAudioHeapMan_AllocData(((s32)p0 * (s32)p1), 4);
        return;
    }
    iSAudioHeapMan_AllocSram(((s32)p0 * (s32)p1), *(u16 *)((u8 *)&gAudioSramAlign));
}

#pragma thumb reset
