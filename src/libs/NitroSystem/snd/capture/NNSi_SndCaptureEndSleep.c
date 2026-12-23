#include <nitro/types.h>
#include <w44/sndout.h>

#pragma thumb on

void MIi_CpuClear32(u32 val, void *dst, u32 size);
void DC_FlushRange(void *p, u32 size);
void SND_StartTimer(u32 chMask, u32 a, u32 alarmMask, u32 b);

void NNSi_SndCaptureEndSleep(void) {
    W44SndOut *d = &sCapParam;
    if (d->active) {
        u32 alarmMask = 0;
        d->pos = 0;
        MIi_CpuClear32(0, d->buf0, d->bufSize);
        MIi_CpuClear32(0, d->buf1, d->bufSize);
        DC_FlushRange(d->buf0, d->bufSize);
        DC_FlushRange(d->buf1, d->bufSize);
        if (d->alarm >= 0) {
            alarmMask = 1 << d->alarm;
        }
        SND_StartTimer(d->chMask, d->capMask, alarmMask, 0);
    }
}

#pragma thumb reset
