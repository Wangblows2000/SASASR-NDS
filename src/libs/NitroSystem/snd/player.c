#include <nitro/types.h>
#include "libs/NitroSystem/snd/player.h"
#include "libs/NitroSDK/snd/snd_command.h"
#include "libs/NitroSDK/snd/snd_interface.h"
#include "libs/NitroSDK/snd/snd_work.h"
#include "libs/NitroSystem/fnd/list.h"
#include "libs/NitroSystem/snd/fader.h"
#include "libs/NitroSystem/snd/snd_heap.h"

typedef struct UnkHeapList_020c66d8 UnkHeapList_020c66d8;
typedef struct UnkHeapList_020c6808 UnkHeapList_020c6808;
typedef struct UnkHeapList_020c699c UnkHeapList_020c699c;
typedef struct UnkHeap_020c66d8 UnkHeap_020c66d8;

struct UnkHeap_020c66d8 {
    u8 pad0[8];
    void *data;
    void *f0c;
    u32 idx;
    u8 body[4];
};

struct UnkHeapList_020c66d8 {
    u8 pad0[0xc];
    u8 list[0x18];
};

struct UnkHeapList_020c699c {
    u8 pad0[8];
    u16 count;
    u8 pada[0x18 - 0xa];
    u32 max;
    u8 pad1c[0x24 - 0x1c];
};

struct UnkHeapList_020c6808 {
    u8 list0[0xc];
    u8 list1[0xc];
    u32 max;
    u32 f1c;
    u8 prio;
    u8 pad21[3];
};

#pragma thumb on

void NNS_SndPlayerSetPlayerVolume(s32 p0, s32 p1) {
    *(u8 *)((u8 *)data_02126828 + ((s32)p0 * 0x24)) = p1;
}

void NNS_SndPlayerSetPlayableSeqCount(s32 p0, s32 p1) {
    *(u32 *)((u8 *)data_02126820 + ((s32)p0 * 0x24)) = ((u32)((s32)p1 << 0x10) >> 0x10);
}

void NNS_SndPlayerSetAllocatableChannel(s32 p0, s32 p1) {
    *(u32 *)((u8 *)data_02126824 + ((s32)p0 * 0x24)) = p1;
}

BOOL NNS_SndPlayerCreateHeap(u32 idx, void *heap, u32 size) {
    UnkHeap_020c66d8 *p = ((UnkHeap_020c66d8 * (*)(void *, u32, void (*)(void *), u32, u32))NNS_SndHeapAlloc)(heap, size + 0x14, ((void (*)(void *))PlayerHeapDisposeCallback), 0, 0);
    void *d;
    if (p == NULL) {
        return FALSE;
    }
    p->f0c = NULL;
    p->idx = idx;
    p->data = NULL;
    d = (void *)NNS_SndHeapCreate((s32)p->body, size);
    if (d == NULL) {
        return FALSE;
    }
    p->data = d;
    NNS_FndAppendListObject((NNSFndList *)((UnkHeapList_020c66d8 *)sPlayer)[idx].list, (u8 *)p);
    return TRUE;
}

void NNS_SndPlayerStopSeq(u8 *p0, s32 p1) {
    NNSi_SndPlayerStopSeq(*(u32 *)p0, p1);
}

void NNS_SndPlayerStopSeqAll(u32 arg) {
    int i;
    for (i = 0; i < 16; i++) {
        if (sSeqPlayer[i].state) {
            NNSi_SndPlayerStopSeq((s32)&sSeqPlayer[i], arg);
        }
    }
}

void NNS_SndHandleInit(u8 *p0) {
    *(u32 *)p0 = 0;
}

void NNS_SndHandleReleaseSeq(UnkStruct_020c676c * volatile *h) {
    if (*h) {
        *(s32 *)*h = 0;
        *h = 0;
    }
}

void NNS_SndPlayerSetVolume(UnkStruct_020c676c * volatile *h, u8 v) {
    if (*h) (*h)->b41 = v;
}

void NNS_SndPlayerSetInitialVolume(UnkStruct_020c676c * volatile *h, u8 v) {
    if (*h) (*h)->b40 = v;
}

void NNS_SndPlayerSetChannelPriority(UnkStruct_020c676c * volatile *h, s32 a) {
    if (*h) SND_SetPlayerChannelPriority((*h)->id, a);
}

void NNS_SndPlayerSetTrackPitch(UnkStruct_020c676c * volatile *h, s32 a, s32 b) {
    if (*h) SND_SetTrackPitch((*h)->id, a, b);
}

void NNS_SndPlayerSetTempoRatio(UnkStruct_020c676c * volatile *h, s32 a) {
    if (*h) SND_SetPlayerTempoRatio((*h)->id, a);
}

void NNS_SndPlayerSetSeqNo(UnkStruct_020c676c * volatile *h, u16 x) {
    if (*h) {
        (*h)->mode = 1;
        (*h)->x = x;
    }
}

void NNS_SndPlayerSetSeqArcNo(UnkStruct_020c676c * volatile *h, u16 x, u16 y) {
    if (*h) {
        (*h)->mode = 2;
        (*h)->x = x;
        (*h)->y = y;
    }
}

void NNSi_SndPlayerInit(void) {
    int i;
    NNS_FndInitList(sPrioList, 0x14);
    NNS_FndInitList(sFreeList, 0x14);
    for (i = 0; i < 16; i++) {
        sSeqPlayer[i].state = 0;
        sSeqPlayer[i].playerNo = i;
        NNS_FndAppendListObject((NNSFndList *)sFreeList, (u8 *)&sSeqPlayer[i]);
    }
    for (i = 0; i < 32; i++) {
        UnkHeapList_020c6808 *h = &((UnkHeapList_020c6808 *)sPlayer)[i];
        NNS_FndInitList(h->list0, 0xc);
        NNS_FndInitList(h->list1, 0);
        h->prio = 0x7f;
        h->max = 1;
        h->f1c = 0;
    }
}

void NNSi_SndPlayerMain(void)
{
    NNSSndSeqPlayer *next;
    u32 status;
    s32 a;
    NNSSndSeqPlayer *p;
    s32 b;
    s32 vol;

    status = SND_GetPlayerStatus();
    p = (NNSSndSeqPlayer *)NNS_FndGetNextListObject(sPrioList, (s32)NULL);

    while (p != NULL) {
        next = (NNSSndSeqPlayer *)NNS_FndGetNextListObject(sPrioList, (s32)p);
        if (!p->startFlag) {
            if (SND_IsFinishedCommandTag(p->commandTag)) {
                p->startFlag = 1;
            }
        }
        if (p->startFlag && !(status & (1 << p->playerNo))) {
            ShutdownPlayer_player((W44Player_ShutdownPlayer_player *)p);
        } else {
            NNSi_SndFaderUpdate((NNSSndFader *)((u8 *)&p->fader));
            a = SNDi_DecibelTable[p->extVolume];
            b = SNDi_DecibelTable[p->initVolume];
            vol = SNDi_DecibelTable[p->player->volume];
            {
                s32 d = SNDi_DecibelTable[NNSi_SndFaderGet(((u8 *)&p->fader)) >> 8];
                vol = d + (vol + (b + a));
            }
            if (vol < -0x8000) {
                vol = -0x8000;
            } else if (vol > 0x7fff) {
                vol = 0x7fff;
            }
            if (vol != p->volume) {
                SND_SetPlayerVolume(p->playerNo, vol);
                p->volume = vol;
            }
            if (p->state == 2 && NNSi_SndFaderIsFinished((NNSSndFader *)((u8 *)&p->fader))) {
                ForceStopSeq((s32)p);
            }
            if (p->prepareFlag) {
                SND_StartPreparedSeq(p->playerNo);
                p->prepareFlag = 0;
            }
        }
        p = next;
    }
}

UnkPlayer_020c699c *NNSi_SndPlayerAllocSeqPlayer(UnkPlayer_020c699c **handle, int idx, int prio) {
    UnkHeapList_020c699c *h = &((UnkHeapList_020c699c *)sPlayer)[idx];
    UnkPlayer_020c699c *p;
    if (*handle != NULL) {
        ((void (*)(UnkPlayer_020c699c **))NNS_SndHandleReleaseSeq)(handle);
    }
    if (h->count >= h->max) {
        p = (UnkPlayer_020c699c *)NNS_FndGetNextListObject((u8 *)h, (s32)NULL);
        if (p == NULL) {
            return NULL;
        }
        if (prio < p->prio) {
            return NULL;
        }
        ForceStopSeq((s32)p);
    }
    p = (UnkPlayer_020c699c *)AllocSeqPlayer(prio);
    if (p == NULL) {
        return NULL;
    }
    InsertPlayerList((NNSFndList *)h, (NNSSndSeqPlayer *)p);
    p->handle = handle;
    *handle = p;
    return p;
}

void NNSi_SndPlayerFreeSeqPlayer(s32 p0) {
    ShutdownPlayer_player((W44Player_ShutdownPlayer_player *)p0);
}

void NNSi_SndPlayerStartSeq(u8 *p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    SND_PrepareSeq(*(u8 *)((u8 *)p0 + 0x3c), p1, p2, p3);
    s32 t1 = *(u32 *)((u8 *)t0 + 0x1c);
    if (t1 != 0) {
        SND_SetTrackAllocatableChannel(*(u8 *)((u8 *)p0 + 0x3c), 0xffff, t1);
    }
    InitPlayer(p0);
    s32 t2 = SND_GetCurrentCommandTag();
    *(u32 *)((u8 *)p0 + 0x30) = t2;
    *(u8 *)((u8 *)p0 + 0x2f) = 1;
    *(u8 *)((u8 *)p0 + 0x2c) = 1;
}

void NNSi_SndPlayerStopSeq(s32 p0, s32 p1) {
    if ((s32)p0 != 0) {
        s32 t0 = *(u8 *)((u8 *)p0 + 0x2c);
        if (t0 != 0) {
            if ((s32)p1 == 0) {
                ((s32 (*)())ForceStopSeq)(p0, t0, p1);
                return;
            }
            NNSi_SndFaderSet(((u8 *)p0 + 0x1c), 0, p1);
            SetPlayerPriority((u8 *)p0, 0);
            *(u8 *)((u8 *)p0 + 0x2c) = 2;
        }
    }
}

void *NNSi_SndPlayerAllocHeap(int idx, W44Player_NNSi_SndPlayerAllocHeap *player) {
    NNSSndSeqPlayer *node = (NNSSndSeqPlayer *)NNS_FndGetNextListObject(((W44HeapList *)sPlayer)[idx].list1, (s32)NULL);
    if (node == NULL) {
        return NULL;
    }
    NNS_FndRemoveListObject((W42List *)((W44HeapList *)sPlayer)[idx].list1, node);
    node->playerLink.prevObject = player;
    player->node = node;
    NNS_SndHeapClear((NNSSndHeap *)node->heap);
    return node->heap;
}

void InitPlayer(u8 *p0) {
    *(u8 *)((u8 *)p0 + 0x2e) = 0;
    *(u8 *)((u8 *)p0 + 0x2d) = 0;
    *(u8 *)((u8 *)p0 + 0x2f) = 0;
    *(u8 *)((u8 *)p0 + 0x40) = 0x7f;
    *(u8 *)((u8 *)p0 + 0x41) = 0x7f;
    *(u16 *)((u8 *)p0 + 0x34) = 0;
    *(u16 *)((u8 *)p0 + 0x3e) = 0;
    ((s32 (*)())NNSi_SndFaderInit)(((u8 *)p0 + 0x1c), 0);
    NNSi_SndFaderSet(((u8 *)p0 + 0x1c), 0x7f00, 1);
}

void InsertPlayerList(NNSFndList *h, NNSSndSeqPlayer *p) {
    NNSSndSeqPlayer *n;
    for (n = (NNSSndSeqPlayer *)NNS_FndGetNextListObject((u8 *)h, (s32)NULL); n != NULL; n = (NNSSndSeqPlayer *)NNS_FndGetNextListObject((u8 *)h, (s32)n)) {
        if (p->prio < n->prio) {
            break;
        }
    }
    NNS_FndInsertListObject((W42List *)h, n, p);
    p->player = (NNSSndPlayer *)h;
}

void InsertPrioList(NNSSndSeqPlayer *p) {
    NNSSndSeqPlayer *n;
    for (n = (NNSSndSeqPlayer *)NNS_FndGetNextListObject(sPrioList, (s32)NULL); n != NULL; n = (NNSSndSeqPlayer *)NNS_FndGetNextListObject(sPrioList, (s32)n)) {
        if (p->prio < n->prio) {
            break;
        }
    }
    NNS_FndInsertListObject((W42List *)sPrioList, n, p);
}

void ForceStopSeq(s32 p0) {
    if (*(u8 *)((u8 *)p0 + 0x2c) == 2) {
        SND_SetPlayerVolume(*(u8 *)((u8 *)p0 + 0x3c), -723);
    }
    SND_StopSeq(*(u8 *)((u8 *)p0 + 0x3c));
    ShutdownPlayer_player((W44Player_ShutdownPlayer_player *)p0);
}

s32 AllocSeqPlayer(s32 p0) {
    s32 t0 = NNS_FndGetNextListObject(sFreeList, 0);
    s32 v1 = t0;
    if (t0 == 0) {
        s32 t2 = NNS_FndGetNextListObject(sPrioList, 0);
        s32 t3 = *(u8 *)(t2 + 0x3d);
        if ((s32)p0 < t3) {
            return 0;
        }
        ((s32 (*)())ForceStopSeq)(t2, t3);
        v1 = t2;
    }
    NNS_FndRemoveListObject((W42List *)sFreeList, (void *)v1);
    *(u8 *)(v1 + 0x3d) = p0;
    InsertPrioList((NNSSndSeqPlayer *)v1);
    return v1;
}

void ShutdownPlayer_player(W44Player_ShutdownPlayer_player *p) {
    W44HeapList *h;
    if (p->handle != NULL) {
        *p->handle = NULL;
        p->handle = NULL;
    }
    h = p->list;
    NNS_FndRemoveListObject((W42List *)h, p);
    p->list = NULL;
    if (p->node != NULL) {
        NNS_FndAppendListObject((NNSFndList *)h->list1, (u8 *)p->node);
        p->node->player = NULL;
        p->node = NULL;
    }
    NNS_FndRemoveListObject((W42List *)sPrioList, p);
    NNS_FndAppendListObject((NNSFndList *)sFreeList, (u8 *)p);
    p->active = 0;
}

void PlayerHeapDisposeCallback(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 != 0) {
        NNS_SndHeapDestroy((u8 *)t0);
        s32 t1 = *(u32 *)((u8 *)p0 + 0xc);
        if (t1 != 0) {
            *(u32 *)((u8 *)t1 + 0x8) = 0;
            return;
        }
        ((s32 (*)())NNS_FndRemoveListObject)((((s32)sPlayer + (*(u32 *)((u8 *)p0 + 0x10) * 0x24)) + 0xc), p0, sPlayer);
    }
}

void SetPlayerPriority(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    if (t0 != 0) {
        NNS_FndRemoveListObject((W42List *)t0, p0);
        *(u32 *)((u8 *)p0 + 0x4) = 0;
    }
    NNS_FndRemoveListObject((W42List *)sPrioList, p0);
    *(u8 *)((u8 *)p0 + 0x3d) = p1;
    if (t0 != 0) {
        InsertPlayerList((NNSFndList *)t0, (NNSSndSeqPlayer *)p0);
    }
    InsertPrioList((NNSSndSeqPlayer *)p0);
}

#pragma thumb reset

