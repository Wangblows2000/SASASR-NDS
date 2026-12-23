#include <nitro/types.h>
#include <w44/sndout.h>

#pragma thumb on

void NNSi_SndCaptureBeginSleep(void) {
    W44SndOut *d = &sCapParam;
    if (d->active) {
        u32 old;
        SND_StopTimer(d->chMask, d->capMask, d->alarm >= 0 ? 1 << d->alarm : 0, 0);
        old = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(old);
    }
}

#pragma thumb reset
