#include <nitro/types.h>
#include "libs/NitroSystem/snd/capture.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_message.h"
#include "libs/NitroSDK/snd/snd_command.h"
#include "libs/NitroSDK/snd/snd_interface.h"
#include "libs/NitroSystem/snd/fader.h"
#include "libs/NitroSystem/snd/resource_mgr.h"

#pragma thumb on

void NNSi_SndCaptureInit(void) {
    *(u32 *)sIsThreadCreated = 0;
    *(u32 *)((u8 *)&sCapParam) = 0;
}

#pragma thumb reset

/* sCapParam */

#pragma thumb on

void NNSi_SndCaptureMain(void) {
    NNSiSndCaptureParam *d = &sCapParam;
    if (d->activeFlag && d->type == 0) {
        NNSSndFader *f = &d->fader;
        s32 v;
        NNSi_SndFaderUpdate(f);
        if (d->stopOnFadeEnd && NNSi_SndFaderIsFinished(f)) {
            NNSi_SndCaptureStop();
            return;
        }
        v = NNSi_SndFaderGet((u8 *)f) >> 8;
        if (v != d->volume) {
            SND_SetChannelVolume(d->channelMask, v, 0);
            d->volume = v;
        }
    }
}

#pragma thumb reset

/* sCapParam */

#pragma thumb on

void NNSi_SndCaptureStop(void) {
    NNSiSndCaptureParam *d = &sCapParam;
    if (d->activeFlag) {
        BOOL hasAlarm = d->alarmNo >= 0 ? TRUE : FALSE;
        SND_StopTimer(d->channelMask, d->captureMask, hasAlarm ? 1 << d->alarmNo : 0, 0);
        if (hasAlarm) {
            u32 old = SND_GetCurrentCommandTag();
            SND_FlushCommand(1);
            SND_WaitForCommandProc(old);
            while (OS_ReceiveMessage((OSMessageQueue *)sMesgQ, NULL, 0)) {
            }
        }
        if (d->captureMask) {
            NNS_SndUnlockCapture(d->captureMask);
        }
        if (d->lockedChannelMask) {
            NNS_SndUnlockChannel(d->lockedChannelMask);
        }
        if (hasAlarm) {
            NNS_SndFreeAlarm(d->alarmNo);
        }
        if (d->type == 1) {
            SND_SetOutputSelector(0, 0, 0, 0);
        }
        d->activeFlag = 0;
    }
}

#pragma thumb reset

/* sCapParam */

#pragma thumb on

void NNSi_SndCaptureBeginSleep(void) {
    NNSiSndCaptureParam *d = &sCapParam;
    if (d->activeFlag) {
        u32 old;
        SND_StopTimer(d->channelMask, d->captureMask, d->alarmNo >= 0 ? 1 << d->alarmNo : 0, 0);
        old = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(old);
    }
}

#pragma thumb reset

/* sCapParam */

#pragma thumb on

void NNSi_SndCaptureEndSleep(void) {
    NNSiSndCaptureParam *d = &sCapParam;
    if (d->activeFlag) {
        u32 alarmMask = 0;
        d->curBlock = 0;
        MIi_CpuClear32(0, d->buffer_L, d->bufSize);
        MIi_CpuClear32(0, d->buffer_R, d->bufSize);
        DC_FlushRange(d->buffer_L, d->bufSize);
        DC_FlushRange(d->buffer_R, d->bufSize);
        if (d->alarmNo >= 0) {
            alarmMask = 1 << d->alarmNo;
        }
        SND_StartTimer(d->channelMask, d->captureMask, alarmMask, 0);
    }
}

#pragma thumb reset

