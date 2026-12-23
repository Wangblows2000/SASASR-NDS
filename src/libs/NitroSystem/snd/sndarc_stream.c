#include <nitro/types.h>
#include "libs/NitroSystem/snd/sndarc_stream.h"
#include "engine/Resource/File.h"
#include "libs/DWC/match/dwc_match.h"
#include "libs/NitroSDK/fs/fs_file.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_mutex.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSystem/fnd/list.h"
#include "libs/NitroSystem/snd/fader.h"
#include "libs/NitroSystem/snd/snd_heap.h"
#include "libs/NitroSystem/snd/player.h"
#include "libs/NitroSystem/snd/sndarc.h"
#include "libs/NitroSystem/snd/stream.h"

typedef struct UnkStrmMgr_020c8a84 UnkStrmMgr_020c8a84;
typedef struct UnkStrm_020c8150 UnkStrm_020c8150;
typedef struct UnkStrm_020c83f0 UnkStrm_020c83f0;
typedef struct UnkStrm_020c85cc UnkStrm_020c85cc;
typedef struct UnkStruct_02127200 UnkStruct_02127200;

struct UnkStrm_020c85cc {
    u8 pad0[0xc8];
    u8 fmt;      /* 0xc8 */
    u8 pad_c9;
    u8 numCh;    /* 0xca */
    u8 pad_cb;
    u16 rate;    /* 0xcc */
    u16 timer;   /* 0xce */
    u8 padd0[0xf0 - 0xd0];
    u8 vol[0x118 - 0xf0]; /* 0xf0 */
    u32 b0 : 1;  /* 0x118 */
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 f11c;    /* 0x11c */
    u32 f120;    /* 0x120 */
    u32 f124;    /* 0x124 */
    s32 n128;    /* 0x128 */
    u8 len;      /* 0x12c */
    u8 pad12d;
    u8 name[6];  /* 0x12e */
    void *buf;   /* 0x134 */
    u32 size;    /* 0x138 */
    u32 f13c;
    u32 f140;
    u32 f144;
    u32 f148;
    u32 f14c;
    u8 pad150[0x15c - 0x150];
    u32 f15c;
    u32 f160;
    u32 f164;
    u32 f168;
    BOOL (*setup)(struct UnkStrm_020c85cc *, u32); /* 0x16c */
    void (*cb)(struct UnkStrm_020c85cc *); /* 0x170 */
};

struct UnkStrmMgr_020c8a84 {
    s32 initialized;
    u8 *heap;
};

struct UnkStrm_020c8150 {
    u8 pad0[0x64];
    u8 file[0xb4];
    u32 active : 1;
    u8 pad11c[0xc];
    u32 f128;
    u8 f12c;
    u8 pad12d[7];
    u32 f134;
    u32 f138;
    u8 pad13c[0x14];
    s32 id;
    u8 pad154[0x28];
};

struct UnkStruct_02127200 {
    u8 pad0[0x12c];
    u8 len;
    u8 pad12d;
    u8 name[6];
    void *buf;
    u32 size;
    u8 pad13c[0x17c - 0x13c];
};

struct UnkStrm_020c83f0 {
    u8 pad0[0xf0];
    u8 fader[0x28];
    s32 active : 1;
    s32 playing : 1;
    s32 startReq : 1;
    s32 autoStop : 1;
    void *player;
    s32 startArg;
    u8 pad124[0x38];
    s32 vol;
    s32 vol2;
    s32 curVol;
    u8 pad168[0x14];
};

#pragma optimization_level 2
#pragma thumb on
void NNS_SndArcStrmInit(s32 a0, s32 a1)
{
    s32 j;
    s32 i;

    if ((*(SndArcStrmState *)sState_sndarc_stream).initialized) {
        NNS_SndArcStrmSetupPlayer((void *)a1);
        return;
    }
    (*(SndArcStrmState *)sState_sndarc_stream).initialized = 1;
    NNS_FndInitList(sFreeCommandList, 0);
    for (j = 0; j < 8; j++) {
        NNS_FndAppendListObject((NNSFndList *)sFreeCommandList, sCommandBuffer[j]);
    }
    OS_InitMutex((OSMutex *)sDecodeBufferMutex);
    (*(SndArcStrmState *)sState_sndarc_stream).decodeBuffer = sDecodeBuffer;
    for (i = 0; i < 4; i++) {
        UnkStrm_020c8150 *s = (UnkStrm_020c8150 *)&sStrmPlayer[i];
        s->active = 0;
        FS_InitFile((UnkStruct_020cb280 *)s->file);
        NNS_SndStrmInit((W44Strm *)s);
        s->id = i;
        s->f12c = 0;
        s->f134 = 0;
        s->f138 = 0;
        s->f128 = 0;
    }
    NNS_SndArcStrmSetupPlayer((void *)a1);
    StrmThread_Init(sStrmThread, a0);
}
#pragma thumb reset
#pragma optimization_level reset

#pragma thumb on

BOOL NNS_SndArcStrmSetupPlayer(void *heap) {
    int i;
    for (i = 0; i < 4; i++) {
        UnkStruct_02127200 *e = (UnkStruct_02127200 *)&sStrmPlayer[i];
        const u8 *s = NNS_SndArcGetStrmPlayerInfo(i);
        if (s != 0) {
            int j;
            e->len = s[0];
            for (j = 0; j < s[0]; j++) {
                e->name[j] = s[1 + j];
            }
            if (heap != 0) {
                u32 size = e->len << 11;
                void *buf = NNS_SndHeapAlloc(heap, size, ((void (*)(void *, u32, u32, u32))ArcStrm_BufferDisposeCallback), (u32)e, 0);
                if (buf == 0) {
                    return FALSE;
                }
                ForceStopStrm_sndarc_stream((UnkStrm_02127200 *)e);
                e->buf = buf;
                e->size = size;
            }
        }
    }
    return TRUE;
}

s32 NNS_SndArcStrmPrepare(s32 p0, s32 p1, s32 p2) {
    s32 t0 = (s32)NNS_SndArcGetStrmInfo(p1);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = ArcStrm_Prepare((void *)p0, (NNSSndArcStrmInfo *)t0, *(u8 *)((u8 *)t0 + 0x6), *(u8 *)((u8 *)t0 + 0x5), p1, p2, 0, 0, 0, 0);
    return t1;
}

void NNS_SndArcStrmStartPrepared(u8 **p) {
    if (*p != 0) {
        *(u32 *)(*(u8 *volatile *)p + 0x118) |= 4;
    }
}

s32 NNS_SndArcStrmStart(s32 p0, s32 p1, s32 p2) {
    s32 t0 = NNS_SndArcStrmPrepare(p0, p1, p2);
    if (t0 == 0) {
        return 0;
    }
    NNS_SndArcStrmStartPrepared((u8 **)p0);
    return 1;
}

void NNS_SndArcStrmStop(void **p, s32 a) {
    if (*(void *volatile *)p != 0) {
        ArcStrm_Stop((s32)(*(void *volatile *)p), a);
    }
}

void NNS_SndArcStrmSetChannelVolume(void **p, s32 a, s32 i) {
    if (*(void *volatile *)p != 0) {
        NNS_SndStrmSetChannelVolume(*(void *volatile *)p, a, SNDi_DecibelTable[i]);
    }
}

void NNS_SndStrmHandleInit(u8 *p0) {
    *(u32 *)p0 = 0;
}

void NNS_SndStrmHandleRelease(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    if (t0 != 0) {
        *(u32 *)((u8 *)t0 + 0x154) = 0;
        *(u32 *)p0 = 0;
    }
}

u32 NNS_SndArcStrmGetCurrentPlayingPos(u8 **p) {
    u8 *o;
    if (*(u8 *volatile *)p == 0) {
        return 0;
    }
    o = *p;
    return (u64)*(u32 *)(o + 0x168) * 1000ULL / *(u16 *)(o + 0xcc);
}

u32 NNS_SndArcStrmGetTimeLength(u8 **p) {
    u8 *o;
    if (*(u8 *volatile *)p == 0) {
        return 0;
    }
    o = *p;
    return (u64)*(u32 *)(o + 0xd4) * 1000ULL / *(u16 *)(o + 0xcc);
}

void NNSi_SndArcStrmMain(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        UnkStrm_020c83f0 *s = (UnkStrm_020c83f0 *)&sStrmPlayer[i];
        if (!s->active) {
            continue;
        }
        if (s->player == NULL) {
            ForceStopStrm_sndarc_stream((UnkStrm_02127200 *)s);
            continue;
        }
        if (s->startReq && s->startArg != 0) {
            NNS_SndStrmStart((u8 *)s);
            s->playing = 1;
            s->startReq = 0;
        }
        if (s->playing) {
            s32 vol;
            NNSi_SndFaderUpdate((NNSSndFader *)s->fader);
            vol = SNDi_DecibelTable[s->vol];
            {
                s32 f = NNSi_SndFaderGet(s->fader) >> 8;
                s32 b = SNDi_DecibelTable[f];
                vol = SNDi_DecibelTable[s->vol2] + (b + vol);
            }
            if (vol != s->curVol) {
                NNS_SndStrmSetVolume((W44Strm *)s, vol);
                s->curVol = vol;
            }
            if (s->autoStop && NNSi_SndFaderIsFinished((NNSSndFader *)s->fader)) {
                ForceStopStrm_sndarc_stream((UnkStrm_02127200 *)s);
            }
        }
    }
}
#pragma thumb reset

/* stream-player entry, 4 entries at sStrmPlayer, size 0x17c */

#pragma thumb on

UnkStrm_02127200 *AllocPlayer(UnkStrm_02127200 **handle, int idx, s32 prio) {
    UnkStrm_02127200 *e;
    if (*handle != 0) {
        NNS_SndStrmHandleRelease((u8 *)handle);
    }
    e = &sStrmPlayer[idx];
    if (e->buf == 0) {
        return 0;
    }
    if (e->b0) {
        if (prio < e->prio) {
            return 0;
        }
        ForceStopStrm_sndarc_stream(e);
    }
    e->prio = prio;
    e->b0 = 1;
    e->handle = handle;
    *handle = e;
    return e;
}

#pragma thumb reset

/* stream-player entry, 4 entries at sStrmPlayer, size 0x17c */

#pragma thumb on

void FreePlayer(UnkStrm_02127200 *e) {
    if (e->handle != 0) {
        *e->handle = 0;
        e->handle = 0;
    }
    e->b0 = 0;
    e->b2 = 0;
    e->b1 = 0;
}

BOOL ArcStrm_Prepare(void *handle, NNSSndArcStrmInfo *info, int idx, s32 prio, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9) {
    UnkStrm_020c85cc *e;
    int fmt;
    int ch;

    e = (UnkStrm_020c85cc *)AllocPlayer(handle, idx, prio);
    if (e == 0) {
        return FALSE;
    }
    ArcStrm_SetSourceFuncs((s32)e, info->fileId);
    if (!e->setup(e, info->fileId)) {
        FreePlayer((UnkStrm_02127200 *)e);
        return FALSE;
    }
    e->f168 = (u32)(((u64)e->rate * a5) / 1000);
    if (e->f168 != 0 && e->fmt == 2) {
        e->b4 = 1;
    } else {
        e->b4 = 0;
    }
    e->f11c = 4;
    e->b5 = 0;
    e->b1 = 0;
    e->f120 = 0;
    e->b2 = 0;
    e->b3 = 0;
    e->f124 = 0;
    e->f13c = a6;
    e->f140 = a7;
    e->f144 = a8;
    e->f148 = a9;
    e->f14c = a4;
    e->f164 = 0;
    e->f15c = info->volume;
    e->f160 = 0x7f;
    NNSi_SndFaderInit(e->vol);
    NNSi_SndFaderSet(e->vol, 0x7f << 8, 1);
    switch (e->fmt) {
    case 0:
        fmt = 0;
        break;
    case 1:
    case 2:
        fmt = 1;
        break;
    }
    ch = e->numCh;
    if (info->flags & 1) {
        ch = 2;
    }
    if (ch > e->len) {
        ch = e->len;
    }
    e->b6 = (ch == 1);
    if (!AllocChannel((s32)e, ch, (s32)e->name)) {
        e->cb(e);
        FreePlayer((UnkStrm_02127200 *)e);
        return FALSE;
    }
    if (!NNS_SndStrmSetup((UnkStrm_020c6d58 *)e, fmt, e->buf, e->size * ch / e->len, e->timer, 4, ArcStrm_StreamCallback, e)) {
        FreeChannel((s32)e);
        e->cb(e);
        FreePlayer((UnkStrm_02127200 *)e);
        return FALSE;
    }
    if (ch == 2) {
        NNS_SndStrmSetChannelPan((u8 *)e, 0, 0);
        NNS_SndStrmSetChannelPan((u8 *)e, 1, 0x7f);
    }
    return TRUE;
}

void ArcStrm_Stop(s32 p0, s32 p1) {
    s32 t0 = ((s32)(*(u32 *)((u8 *)p0 + 0x118) << 0x1e) >> 0x1f);
    if (t0 == 0) {
        ForceStopStrm_sndarc_stream((UnkStrm_02127200 *)p0);
        return;
    }
    if ((s32)p1 == 0) {
        ForceStopStrm_sndarc_stream((UnkStrm_02127200 *)p0);
        return;
    }
    NNSi_SndFaderSet(((u8 *)p0 + 0xf0), 0, p1);
    *(u32 *)((u8 *)p0 + 0x118) = (8 | *(u32 *)((u8 *)p0 + 0x118));
    *(u32 *)((u8 *)p0 + 0x158) = 0;
}

#pragma thumb reset

/* stream-player entry, 4 entries at sStrmPlayer, size 0x17c */

#pragma thumb on

void ForceStopStrm_sndarc_stream(UnkStrm_02127200 *e) {
    OS_LockMutex((OSMutex *)data_021288b8);
    if (sState_sndarc_stream[1] != 0) {
        OS_LockMutex((OSMutex *)(sState_sndarc_stream[1] + 0x10c8));
    }
    if (e->b1) {
        NNS_SndStrmStop((u8 *)e);
    }
    if (e->b0) {
        e->cb(e);
    }
    ShutdownPlayer_sndarc_stream((s32)e);
    OS_UnlockMutex((s32)data_021288b8);
    if (sState_sndarc_stream[1] != 0) {
        OS_UnlockMutex((s32)(sState_sndarc_stream[1] + 0x10c8));
    }
}

void ShutdownPlayer_sndarc_stream(s32 p0) {
    s32 t0 = ((s32)(*(u32 *)((u8 *)p0 + 0x118) << 0x1f) >> 0x1f);
    if (t0 != 0) {
        ((s32 (*)())FreeChannel)(p0, t0);
        ((s32 (*)())*(u32 *)((u8 *)p0 + 0x170))(p0, *(u32 *)((u8 *)p0 + 0x170));
        RemoveCommandByPlayer(data_021288d0, (void *)p0);
        s32 t1 = *(u32 *)((u8 *)sState_sndarc_stream + 0x4);
        if (t1 != 0) {
            RemoveCommandByPlayer((void *)(t1 + 0x10e0), (void *)p0);
        }
        FreePlayer((UnkStrm_02127200 *)p0);
    }
}

s32 AllocChannel(s32 p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x128);
    if (t0 == 0) {
        s32 t1 = ((s32 (*)())NNS_SndStrmAllocChannel)(p0, p1, p2, t0);
        if (t1 == 0) {
            return 0;
        }
    }
    *(u32 *)((u8 *)p0 + 0x128) = (*(u32 *)((u8 *)p0 + 0x128) + 0x1);
    return 1;
}

void FreeChannel(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x128);
    if (t0 != 0) {
        *(u32 *)((u8 *)p0 + 0x128) = (t0 - 0x1);
        if ((t0 - 0x1) == 0) {
            ((s32 (*)())NNS_SndStrmFreeChannel)(p0, 0x128, (t0 - 0x1));
        }
    }
}

void StrmThread_Init(u8 *o, u32 prio) {
    OS_CreateThread((OSThread *)o, ((void (*)(void *))StrmThread_Proc), (u32)o, (u32)(o + 0x10c0), 0x1000, prio);
    NNS_FndInitList(o + 0x10e0, 0);
    OS_InitMutex((OSMutex *)(o + 0x10c8));
    *(u32 *)(o + 0x10c4) = 0;
    *(u32 *)(o + 0x10c0) = 0;
    OS_WakeupThreadDirect(o);
}

void RemoveCommandByPlayer(void *list, void *owner) {
    u32 en = OS_DisableInterrupts();
    SndStrmCommand *n = (SndStrmCommand *)NNS_FndGetNextListObject(list, 0);
    while (n != 0) {
        SndStrmCommand *next = (SndStrmCommand *)NNS_FndGetNextListObject(list, (s32)n);
        if (n->player == owner) {
            NNS_FndRemoveListObject(list, n);
            FreeCommandBuffer((s32)n);
        }
        n = next;
    }
    OS_RestoreInterrupts(en);
}

UnkNode_020c8990 *StrmThread_PopCommand(void *list) {
    u32 en = OS_DisableInterrupts();
    UnkNode_020c8990 *n = (UnkNode_020c8990 *)NNS_FndGetNextListObject(list, 0);
    if (n != 0) {
        NNS_FndRemoveListObject(list, n);
        (*(s32 *)(n->owner + 0x124))--;
    }
    OS_RestoreInterrupts(en);
    return n;
}

s32 AllocCommandBuffer(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = NNS_FndGetNextListObject(sFreeCommandList, 0);
    if (t1 != 0) {
        NNS_FndRemoveListObject((W42List *)sFreeCommandList, (void *)t1);
    }
    OS_RestoreInterrupts(t0);
    return t1;
}

void FreeCommandBuffer(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    NNS_FndAppendListObject((NNSFndList *)sFreeCommandList, (u8 *)p0);
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset

/* stream-player entry, 4 entries at sStrmPlayer, size 0x17c */

#pragma thumb on

void ArcStrm_BufferDisposeCallback(void *buf, u32 a, UnkStrm_02127200 *e) {
    if (buf == e->buf) {
        OS_LockMutex((OSMutex *)data_021288b8);
        if (sState_sndarc_stream[1] != 0) {
            OS_LockMutex((OSMutex *)(sState_sndarc_stream[1] + 0x10c8));
        }
        ForceStopStrm_sndarc_stream(e);
        e->buf = 0;
        e->size = 0;
        e->len = 0;
        if (e->n128 > 0) {
            NNS_SndStrmFreeChannel((u8 *)e);
            e->n128 = 0;
        }
        OS_UnlockMutex((s32)data_021288b8);
        if (sState_sndarc_stream[1] != 0) {
            OS_UnlockMutex((s32)(sState_sndarc_stream[1] + 0x10c8));
        }
    }
}

void ArcStrm_StreamCallback(s32 type, s32 num, const u32 *items, s32 arg, s32 unused, NNSSndStrmPlayer *owner)
{
    SndStrmCommand *node;
    s32 i;
    u8 *base;

    if (owner->commandCount >= 2) {
        for (node = (SndStrmCommand *)NNS_FndGetNextListObject(data_021288d0, (s32)NULL); node != NULL; node = (SndStrmCommand *)NNS_FndGetNextListObject(data_021288d0, (s32)node)) {
            if (node->player == owner) {
                break;
            }
        }
        for (i = 0; i < node->numChannels; i++) {
            MI_CpuFill8((void *)((u32 *)&node->buffer)[i], 0, node->len);
        }
        NNS_FndRemoveListObject((W42List *)data_021288d0, node);
        owner->commandCount--;
        FreeCommandBuffer((s32)node);
    }
    node = (SndStrmCommand *)AllocCommandBuffer();
    node->player = owner;
    node->status = type;
    node->numChannels = num;
    for (i = 0; i < num; i++) {
        ((u32 *)&node->buffer)[i] = items[i];
    }
    node->len = arg;
    base = sStrmThread;
    if (type == 0 && (*(UnkStrmMgr_020c8a84 *)sState_sndarc_stream).heap != NULL) {
        base = (*(UnkStrmMgr_020c8a84 *)sState_sndarc_stream).heap;
    }
    owner->commandCount++;
    NNS_FndAppendListObject((NNSFndList *)(base + 0x10e0), (u8 *)node);
    OS_WakeupThread((OSThreadQueue *)(base + 0x10c0));
}

void ArcStrm_ChangeStrm(UnkStrm_020c8b5c *s)
{
    UnkKey_020c8b5c key;
    UnkInfo_020c8b5c info;
    u32 *hdr;
    u8 format;
    u16 rate;

    key.id = s->id;
    key.pos = s->cur;
    info.data = key.pos;
    info.len = 0;
    if (!s->reqFunc(0, &key, &info, s->reqArg)) {
        return;
    }
    hdr = (u32 *)NNS_SndArcGetStrmInfo(info.data);
    if (hdr == NULL) {
        return;
    }
    format = s->format;
    rate = s->rate;
    s->stop(s);
    ArcStrm_SetSourceFuncs((s32)s, *hdr);
    if (!s->setup(s, *hdr)) {
        return;
    }
    if (rate != s->rate) {
        return;
    }
    if (format == 0 && s->format != 0) {
        return;
    }
    if (format != 0 && s->format == 0) {
        return;
    }
    s->cur = info.data;
    s->loopLen = (u32)(((u64)s->rate * info.len) / 1000);
    if (s->loopLen != 0 && s->format == 2) {
        s->loop = 1;
    } else {
        s->loop = 0;
    }
    s->pending = 0;
}

#pragma always_inline on

static inline s16 DecodeNibble(s32 code, SndAdpcmState *st)
{
    s32 step;
    s32 value;
    s32 index;
    s32 diff;

    value = st->value;
    index = st->index;
    step = kAdpcmStepTable[index];
    diff = step >> 3;

    if (code & 4) {
        diff += step;
    }
    if (code & 2) {
        diff += step >> 1;
    }
    if (code & 1) {
        diff += step >> 2;
    }
    if (code & 8) {
        value -= diff;
        if (value < -0x8000) {
            value = -0x8000;
        }
    } else {
        value += diff;
        if (value > 0x7fff) {
            value = 0x7fff;
        }
    }
    index += kAdpcmIndexTable[code];
    if (index < 0) {
        index = 0;
    } else if (index > 0x58) {
        index = 0x58;
    }
    st->value = value;
    st->index = index;
    return value;
}

static inline void DecodeAdpcm(s16 *dst, const u8 *src, SndAdpcmState *st, u32 offset, u32 samples)
{
    u32 i;
    u32 end = offset + samples;

    if (offset == 0) {
        const u16 *hdr = (const u16 *)src;
        src += 4;
        st->value = hdr[0];
        *(u16 *)&st->index = hdr[1];
    }
    i = offset;
    if (i & 1) {
        *dst = DecodeNibble((*src >> 4) & 0xf, st);
        dst++;
        i++;
        src++;
    }
    while (i < (end & ~1)) {
        *dst++ = DecodeNibble(*src & 0xf, st);
        *dst++ = DecodeNibble((*src >> 4) & 0xf, st);
        i += 2;
        src++;
    }
    if (i < end) {
        *dst = DecodeNibble(*src & 0xf, st);
    }
}

static inline s32 GetFormat(s32 f)
{
    switch (f) {
    case 0:
        return 0;
    default:
        return 1;
    }
}

void ArcStrm_FillBuffers(SndStrmCommand *node)
{
    NNSSndStrmPlayer *s = node->player;
    BOOL looped;
    u32 destOffset;
    u32 rest;
    u32 blockSize;
    u32 offset;
    u32 fileOffset;
    u32 samples;
    u32 size;
    s32 loadSize;
    s32 ch;

    if (s->dataEndFlag && s->dataEndCounter > 0) {
        s->dataEndCounter--;
    }
    destOffset = 0;
    rest = node->len;
    while (rest != 0) {
        u32 blockSamples;
        u32 pos;
        u32 block;

        if (s->dataEndFlag) {
            for (ch = 0; ch < node->numChannels; ch++) {
                MI_CpuFill8((u8 *)node->buffer[ch] + destOffset, 0, rest);
            }
            break;
        }
        block = s->curSample / s->info.blockSamples;
        if (block < s->info.numBlocks - 1) {
            blockSize = s->info.blockSize;
            blockSamples = s->info.blockSamples;
        } else {
            blockSize = s->info.lastBlockSize;
            blockSamples = s->info.lastBlockSamples;
        }
        offset = s->curSample - block * s->info.blockSamples;
        samples = rest;
        if (s->info.format != 0) {
            samples = rest >> 1;
        }
        if (s->seekFlag) {
            if (offset == 0) {
                s->seekFlag = FALSE;
            } else {
                samples = offset;
                offset = 0;
            }
        }
        looped = FALSE;
        if (offset + samples >= blockSamples) {
            samples = blockSamples - offset;
            if (block >= s->info.numBlocks - 1) {
                if (s->info.loopFlag) {
                    looped = TRUE;
                } else {
                    s->dataEndFlag = TRUE;
                }
            }
        }
        pos = offset;
        size = samples;
        switch (s->info.format) {
        case 0:
            loadSize = samples;
            break;
        case 1:
            pos *= 2;
            size = samples * 2;
            loadSize = samples * 2;
            break;
        case 2:
            pos >>= 1;
            loadSize = ((offset + samples + 1) >> 1) - pos;
            if (offset == 0) {
                loadSize += 4;
            } else {
                pos += 4;
            }
            size *= 2;
            break;
        }
        fileOffset = pos + s->info.numChannels * (block * s->info.blockSize);
        fileOffset += s->info.dataOffset;
        for (ch = 0; ch < node->numChannels; ch++) {
            void *buf;
            s32 readSize;
            u8 *dst;
            buf = (u8 *)node->buffer[ch] + destOffset;
            dst = buf;
            if (ch < s->info.numChannels) {
                if (s->info.format == 2) {
                    OS_LockMutex((OSMutex *)sDecodeBufferMutex);
                    buf = (*(SndArcStrmState *)sState_sndarc_stream).decodeBuffer;
                }
                readSize = s->readFunc(s, buf, loadSize, fileOffset + ch * blockSize);
                if (readSize != loadSize) {
                    size = 0;
                    samples = 0;
                    looped = FALSE;
                    s->dataEndFlag = TRUE;
                    if (s->info.format == 2) {
                        OS_UnlockMutex((s32)sDecodeBufferMutex);
                    }
                    break;
                }
                if (s->info.format == 2) {
                    SndAdpcmState *st = &s->adpcm[ch];
                    DecodeAdpcm((s16 *)dst, (*(SndArcStrmState *)sState_sndarc_stream).decodeBuffer, st, offset, samples);
                    OS_UnlockMutex((s32)sDecodeBufferMutex);
                }
            } else if (s->monoFlag) {
                MI_CpuFill8(buf, 0, size);
            } else {
                MI_CpuCopy8((u8 *)node->buffer[0] + destOffset, buf, size);
            }
        }
        if (s->seekFlag) {
            s->seekFlag = FALSE;
            continue;
        }
        if (looped) {
            s->curSample = s->info.loopStart;
        } else {
            s->curSample += samples;
        }
        destOffset += size;
        rest -= size;
        if (s->dataEndFlag && s->arcStrmCallback != NULL) {
            ArcStrm_ChangeStrm((UnkStrm_020c8b5c *)s);
        }
    }
    if (s->callback != NULL) {
        s->callback(node->status, node->numChannels, node->buffer, node->len, GetFormat(s->info.format), s->callbackArg);
    }
    for (ch = 0; ch < node->numChannels; ch++) {
        DC_FlushRange(node->buffer[ch], node->len);
    }
    if (node->status == 0) {
        s->preparedFlag = TRUE;
    }
}

#pragma thumb reset
#pragma always_inline reset

#pragma thumb on

void ArcStrm_SetSourceFuncs(s32 p0, s32 p1) {
    s32 t0 = NNS_SndArcGetFileAddress(p1);
    if (t0 == 0) {
        *(u32 *)((u8 *)p0 + 0x16c) = (u32)ArcStrm_OpenFile;
        *(u32 *)((u8 *)p0 + 0x170) = (u32)ArcStrm_CloseFile;
        *(u32 *)((u8 *)p0 + 0x174) = (u32)ArcStrm_ReadFile;
        *(u32 *)((u8 *)p0 + 0x178) = (u32)ArcStrm_CancelFile;
        return;
    }
    *(u32 *)((u8 *)p0 + 0x16c) = (u32)ArcStrm_OpenMemory;
    *(u32 *)((u8 *)p0 + 0x170) = (u32)ArcStrm_CloseMemory;
    *(u32 *)((u8 *)p0 + 0x174) = (u32)ArcStrm_ReadMemory;
    *(u32 *)((u8 *)p0 + 0x178) = (u32)ArcStrm_CancelMemory;
}

BOOL ArcStrm_OpenFile(u8 *o, u32 idx) {
    if (NNS_SndArcReadFile(idx, o + 0xb0, 0x40, 0) != 0x40) {
        return FALSE;
    }
    {
        SpeechQueueEntry id;
        SndArc_GetFileID(&id);
        if (!FS_OpenFileFast((FSFile *)(o + 0x64), id)) {
            const char *path = (const char *)SndArc_GetFilePath();
            void *a;
            void *b;
            BOOL r1;
            BOOL r2;
            if (path == 0) {
                return FALSE;
            }
            a = (void *)SndArc_GetSeekCacheBuffer();
            b = (void *)SndArc_GetSeekCacheSize();
            if (a == 0) {
                return FALSE;
            }
            if (b == 0) {
                return FALSE;
            }
            r1 = FS_OpenFileEx((FSFile *)(o + 0x64), path, 1);
            r2 = ((BOOL (*)(void *, void *, void *))FS_SetSeekCache)(o + 0x64, a, b);
            if (!r1) {
                return FALSE;
            }
            if (!r2) {
                return FALSE;
            }
        }
    }
    *(u32 *)(o + 0xac) = NNS_SndArcGetFileOffset(idx);
    return TRUE;
}

void ArcStrm_CloseFile(s32 p0) {
    FS_CloseFile((s32)((u8 *)p0 + 0x64));
}

void ArcStrm_ReadFile(s32 p0, s32 p1, s32 p2, s32 p3) {
    FS_SeekFile((FSFile *)((u8 *)p0 + 0x64), (*(u32 *)((u8 *)p0 + 0xac) + (s32)p3), 0);
    FS_ReadFile((FSFile *)((u8 *)p0 + 0x64), (void *)p1, p2);
}

void ArcStrm_CancelFile(s32 p0) {
    FS_CancelFile(((u8 *)p0 + 0x64));
}

s32 ArcStrm_OpenMemory(s32 p0, s32 p1) {
    s32 t0 = NNS_SndArcGetFileAddress(p1);
    *(u32 *)((u8 *)p0 + 0xac) = t0;
    MI_CpuCopy8((const void *)t0, ((u8 *)p0 + 0xb0), 0x40);
    return 1;
}

void ArcStrm_CloseMemory(void) {
}

s32 ArcStrm_ReadMemory(s32 p0, s32 p1, s32 p2, s32 p3) {
    MI_CpuCopy8((const void *)(*(u32 *)((u8 *)p0 + 0xac) + (s32)p3), (void *)p1, p2);
    return (s32)p2;
}

void ArcStrm_CancelMemory(void) {
}

void StrmThread_Proc(u8 *o) {
    for (;;) {
        ((void (*)(void *))OS_SleepThread)(o + 0x10c0);
        for (;;) {
            void *n;
            OS_LockMutex((OSMutex *)(o + 0x10c8));
            n = StrmThread_PopCommand(o + 0x10e0);
            if (n == 0) {
                OS_UnlockMutex((s32)(o + 0x10c8));
                break;
            }
            ArcStrm_FillBuffers(n);
            FreeCommandBuffer((s32)n);
            OS_UnlockMutex((s32)(o + 0x10c8));
        }
    }
}

#pragma thumb reset

