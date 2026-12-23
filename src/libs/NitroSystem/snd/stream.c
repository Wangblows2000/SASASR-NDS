#include <nitro/types.h>
#include "libs/NitroSystem/snd/stream.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/snd/snd_command.h"
#include "libs/NitroSDK/snd/snd_interface.h"
#include "libs/NitroSDK/snd/snd_util.h"
#include "libs/NitroSDK/spi/pm.h"
#include "libs/NitroSystem/fnd/list.h"
#include "libs/NitroSystem/snd/resource_mgr.h"
#include "libs/NitroSystem/snd/types.h"

typedef struct UnkChBuf_020c6d58 UnkChBuf_020c6d58;

struct UnkChBuf_020c6d58 {
    void *buf;
    u32 f4;
};

#pragma thumb on

void NNS_SndStrmInit(W44Strm *s) {
    if (sInitialized_stream == 0) {
        NNS_FndInitList(sStrmList, 0);
        sInitialized_stream = 1;
    }
    s->func0 = ((void (*)(void *))BeginSleep_stream);
    s->arg0 = s;
    s->func1 = ((void (*)(void *))EndSleep_stream);
    s->chMask = 0;
    s->numCh = 0;
    s->arg1 = s;
    s->flags.active = 0;
    s->flags.started = 0;
}

BOOL NNS_SndStrmAllocChannel(NNSSndStrm *s, int n, const u8 *chs) {
    u32 mask = 0;
    int i;
    for (i = 0; i < n; i++) {
        s->channelNo[i] = chs[i];
        mask |= 1 << chs[i];
    }
    if (!NNS_SndLockChannel(mask)) {
        return FALSE;
    }
    s->numChannels = n;
    s->channelMask = mask;
    return TRUE;
}

void NNS_SndStrmFreeChannel(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4c);
    if (t0 != 0) {
        NNS_SndUnlockChannel(t0);
        *(u32 *)((u8 *)p0 + 0x4c) = 0;
        *(u32 *)((u8 *)p0 + 0x50) = 0;
    }
}

BOOL NNS_SndStrmSetup(UnkStrm_020c6d58 *s, s32 fmt, u8 *buf, u32 bufSize, u32 rate, u32 interval, void *cb, void *arg)
{
    u32 period;
    u32 len;
    s32 i;
    u32 e;

    if (s->active) {
        NNS_SndStrmStop((u8 *)s);
    }
    len = bufSize / (s->numCh * (interval << 5));
    s->blkSize = len * interval << 5;
    len = s->blkSize;
    if (fmt == 1) {
        len >>= 1;
    }
    period = (rate * len) / interval;
    s->alarm = NNS_SndAllocAlarm();
    if (s->alarm < 0) {
        return FALSE;
    }
    for (i = 0; i < s->numCh; i++) {
        u32 ch = s->ch[i];
        ((UnkChBuf_020c6d58 *)sStrmChannel)[ch].buf = buf + s->blkSize * i;
        ((UnkChBuf_020c6d58 *)sStrmChannel)[ch].f4 = 0;
        SND_SetupChannelPcm(ch, fmt, (u32)((UnkChBuf_020c6d58 *)sStrmChannel)[ch].buf, 1, 0, s->blkSize >> 2, 0x7f, 0, rate << 5, 0x40);
    }
    SND_SetupAlarm(s->alarm, period, period, (u32)((void (*)(void *))AlarmCallback_stream), (u32)s);
    NNS_FndAppendListObject((NNSFndList *)sStrmList, (u8 *)s);
    s->fmt = fmt;
    s->interval = interval;
    s->cb = cb;
    s->arg = arg;
    s->f40 = 0;
    s->f44 = 0;
    s->active = 1;
    e = OS_DisableInterrupts();
    s->interval = 1;
    StrmCallback_stream((W44Strm *)s, 0);
    s->interval = interval;
    OS_RestoreInterrupts(e);
    return TRUE;
}

void NNS_SndStrmStart(u8 *p0) {
    SND_StartTimer(*(u32 *)((u8 *)p0 + 0x4c), 0, (1 << *(u32 *)((u8 *)p0 + 0x48)), 0);
    if (((s32)(*(u32 *)((u8 *)p0 + 0x2c) << 0x1e) >> 0x1f) == 0) {
        PM_PrependPreSleepCallback((s32)((u8 *)p0 + 0x8));
        PM_AppendPostSleepCallback((s32)((u8 *)p0 + 0x18));
        *(u32 *)((u8 *)p0 + 0x2c) = (2 | *(u32 *)((u8 *)p0 + 0x2c));
    }
}

void NNS_SndStrmStop(u8 *p0) {
    s32 t0 = ((s32)(*(u32 *)((u8 *)p0 + 0x2c) << 0x1f) >> 0x1f);
    if (t0 != 0) {
        ((s32 (*)())ForceStopStrm_stream)(p0, t0);
    }
}

void NNS_SndStrmSetVolume(W44Strm *s, s32 vol) {
    int i;
    s->vol = vol;
    for (i = 0; i < s->numCh; i++) {
        u32 ch = s->ch[i];
        s32 v = SND_CalcChannelVolume(s->vol + sStrmChannel[ch].vol);
        SND_SetChannelVolume(1 << ch, (u8)v, v >> 8);
    }
}

void NNS_SndStrmSetChannelVolume(NNSSndStrm *s, int ch, s32 vol) {
    if (ch <= s->numChannels - 1) {
        s32 v;
        ch = s->channelNo[ch];
        data_02126cdc[ch].vol = vol;
        v = SND_CalcChannelVolume(s->volume + data_02126cdc[ch].vol);
        SND_SetChannelVolume(1 << ch, (u8)v, v >> 8);
    }
}

void NNS_SndStrmSetChannelPan(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = (*(u32 *)((u8 *)p0 + 0x50) - 0x1);
    if ((s32)p1 <= t0) {
        ((s32 (*)())SND_SetChannelPan)((1 << *(u8 *)(((s32)p0 + (s32)p1) + 0x54)), p2, p2, t0);
    }
}

void ForceStopStrm_stream(W44Strm *s) {
    if (s->flags.started) {
        u32 old;
        SND_StopTimer(s->chMask, 0, 1 << s->alarm, 0);
        PM_DeletePreSleepCallback((s32)&s->func0);
        PM_DeletePostSleepCallback((s32)&s->func1);
        s->flags.started = 0;
        old = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(old);
    }
    ShutdownStrm((u8 *)s);
}

void ShutdownStrm(u8 *p0) {
    NNS_SndFreeAlarm(*(u32 *)((u8 *)p0 + 0x48));
    NNS_FndRemoveListObject((W42List *)sStrmList, p0);
    *(u32 *)((u8 *)p0 + 0x2c) = (*(u32 *)((u8 *)p0 + 0x2c) & ~1);
}

void AlarmCallback_stream(s32 p0) {
    StrmCallback_stream((W44Strm *)p0, (void *)1);
}

void StrmCallback_stream(W44Strm *s, void *arg) {
    u32 blkSize = s->bufSize / s->numBlocks;
    u32 ofs = blkSize * s->curBlock;
    int i;
    for (i = 0; i < s->numCh; i++) {
        sBuffer_stream[i] = (void *)((u8 *)sStrmChannel[s->ch[i]].f0 + ofs);
    }
    s->cb(arg, s->numCh, sBuffer_stream, blkSize, s->format, s->cbArg);
    s->curBlock++;
    if (s->curBlock >= s->numBlocks) {
        s->curBlock = 0;
    }
}

void BeginSleep_stream(u8 *p0) {
    if (((s32)(*(u32 *)((u8 *)p0 + 0x2c) << 0x1e) >> 0x1f) != 0) {
        SND_StopTimer(*(u32 *)((u8 *)p0 + 0x4c), 0, (1 << *(u32 *)((u8 *)p0 + 0x48)), 0);
        s32 t0 = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(t0);
    }
}

void EndSleep_stream(W44Strm *s) {
    if (s->flags.started) {
        while (s->curBlock != 0) {
            u32 old = OS_DisableInterrupts();
            StrmCallback_stream(s, (void *)1);
            OS_RestoreInterrupts(old);
        }
        SND_StartTimer(s->chMask, 0, 1 << s->alarm, 0);
    }
}

#pragma thumb reset

