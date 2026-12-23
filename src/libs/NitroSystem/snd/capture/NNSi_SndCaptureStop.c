#include <nitro/types.h>
#include <w44/sndout.h>

#pragma thumb on

BOOL OS_ReceiveMessage(void *q, void *msg, u32 flags);
void NNS_SndUnlockCapture(u32 mask);
void NNS_SndUnlockChannel(u32 mask);
void NNS_SndFreeAlarm(int alarm);
void SND_SetOutputSelector(u32 a, u32 b, u32 c, u32 d);

void NNSi_SndCaptureStop(void) {
    W44SndOut *d = &sCapParam;
    if (d->active) {
        BOOL hasAlarm = d->alarm >= 0 ? TRUE : FALSE;
        SND_StopTimer(d->chMask, d->capMask, hasAlarm ? 1 << d->alarm : 0, 0);
        if (hasAlarm) {
            u32 old = SND_GetCurrentCommandTag();
            SND_FlushCommand(1);
            SND_WaitForCommandProc(old);
            while (OS_ReceiveMessage(sMesgQ, NULL, 0)) {
            }
        }
        if (d->capMask) {
            NNS_SndUnlockCapture(d->capMask);
        }
        if (d->alarmBit) {
            NNS_SndUnlockChannel(d->alarmBit);
        }
        if (hasAlarm) {
            NNS_SndFreeAlarm(d->alarm);
        }
        if (d->mode == 1) {
            SND_SetOutputSelector(0, 0, 0, 0);
        }
        d->active = 0;
    }
}

#pragma thumb reset
