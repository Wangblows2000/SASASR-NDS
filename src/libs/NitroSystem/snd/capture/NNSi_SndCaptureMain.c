#include <nitro/types.h>
#include <w44/sndout.h>

#pragma thumb on

void NNSi_SndFaderUpdate(W44Fader *f);
BOOL NNSi_SndFaderIsFinished(W44Fader *f);
s32 NNSi_SndFaderGet(W44Fader *f);
void NNSi_SndCaptureStop(void);
void SND_SetChannelVolume(u32 mask, u32 vol, s32 shift);

void NNSi_SndCaptureMain(void) {
    W44SndOut *d = &sCapParam;
    if (d->active && d->mode == 0) {
        W44Fader *f = &d->fader;
        s32 v;
        NNSi_SndFaderUpdate(f);
        if (d->autoStop && NNSi_SndFaderIsFinished(f)) {
            NNSi_SndCaptureStop();
            return;
        }
        v = NNSi_SndFaderGet(f) >> 8;
        if (v != d->curVol) {
            SND_SetChannelVolume(d->chMask, v, 0);
            d->curVol = v;
        }
    }
}

#pragma thumb reset
