/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gAudioHeapMan[];
s32 _Znam();
s32 iSAudioHeapMan_AllocData();
extern u8 gAudioSramAlign[];
s32 iSAudioHeapMan_AllocSram();

void Audio_Alloc(s32 p0, s32 p1, s32 p2) {
    s32 t0 = *(u8 *)gAudioHeapMan;
    if (t0 == 0) {
        _Znam(((s32)p0 * (s32)p1), ((s32)p0 * (s32)p1), p2, t0);
        return;
    }
    if ((s32)p2 == 0) {
        iSAudioHeapMan_AllocData(((s32)p0 * (s32)p1), 4);
        return;
    }
    iSAudioHeapMan_AllocSram(((s32)p0 * (s32)p1), *(u16 *)gAudioSramAlign);
}

#pragma thumb reset
