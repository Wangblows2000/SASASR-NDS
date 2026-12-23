#include <nitro/types.h>
#include <w44/sndstrm.h>

#pragma thumb on

void NNS_SndStrmSetVolume(W44Strm *s, s32 vol) {
    int i;
    s->vol = vol;
    for (i = 0; i < s->numCh; i++) {
        u32 ch = s->ch[i];
        s32 v = SND_CalcChannelVolume(s->vol + sStrmChannel[ch].vol);
        SND_SetChannelVolume(1 << ch, (u8)v, v >> 8);
    }
}

#pragma thumb reset
