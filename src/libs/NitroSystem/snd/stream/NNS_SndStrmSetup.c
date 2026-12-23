#include <nitro/types.h>

typedef struct {
    u8 pad0[0x28];
    s32 fmt;
    int active : 1;
    u32 blkSize;
    u32 interval;
    void *cb;
    void *arg;
    u32 f40;
    u32 f44;
    s32 alarm;
    u8 pad4c[4];
    s32 numCh;
    u8 ch[4];
} UnkStrm_020c6d58;

typedef struct {
    void *buf;
    u32 f4;
} UnkChBuf_020c6d58;

extern UnkChBuf_020c6d58 sStrmChannel[];
extern u8 sStrmList[];

void NNS_SndStrmStop(UnkStrm_020c6d58 *s);
s32 NNS_SndAllocAlarm(void);
void SND_SetupChannelPcm(s32 ch, s32 fmt, void *data, s32 loop, s32 a, u32 len, u8 vol, s32 b, u32 timer, s32 pan);
void SND_SetupAlarm(s32 alarm, u32 a, u32 b, void (*cb)(void *), void *arg);
void AlarmCallback_stream(void *arg);
void NNS_FndAppendListObject(void *list, void *obj);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
void StrmCallback_stream(UnkStrm_020c6d58 *s, s32 a);

#pragma thumb on
BOOL NNS_SndStrmSetup(UnkStrm_020c6d58 *s, s32 fmt, u8 *buf, u32 bufSize, u32 rate, u32 interval, void *cb, void *arg)
{
    u32 period;
    u32 len;
    s32 i;
    u32 e;

    if (s->active) {
        NNS_SndStrmStop(s);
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
        sStrmChannel[ch].buf = buf + s->blkSize * i;
        sStrmChannel[ch].f4 = 0;
        SND_SetupChannelPcm(ch, fmt, sStrmChannel[ch].buf, 1, 0, s->blkSize >> 2, 0x7f, 0, rate << 5, 0x40);
    }
    SND_SetupAlarm(s->alarm, period, period, AlarmCallback_stream, s);
    NNS_FndAppendListObject(sStrmList, s);
    s->fmt = fmt;
    s->interval = interval;
    s->cb = cb;
    s->arg = arg;
    s->f40 = 0;
    s->f44 = 0;
    s->active = 1;
    e = OS_DisableInterrupts();
    s->interval = 1;
    StrmCallback_stream(s, 0);
    s->interval = interval;
    OS_RestoreInterrupts(e);
    return TRUE;
}
#pragma thumb reset
