#include <nitro/types.h>
#include "libs/NitroSystem/snd/sndarc_player.h"
#include "libs/NitroSystem/snd/player.h"
#include "libs/NitroSystem/snd/seqdata.h"
#include "libs/NitroSystem/snd/sndarc.h"
#include "libs/NitroSystem/snd/sndarc_loader.h"
#include "libs/NitroSystem/snd/sndarc_stream.h"

typedef struct UnkSeq_020c8044 UnkSeq_020c8044;

struct UnkSeq_020c8044 {
    u8 pad0[0x18];
    u32 dataOfs;
};

#pragma thumb on

BOOL NNS_SndArcPlayerSetup(void *heap) {
    int i;
    NNS_SndArcGetCurrent();
    for (i = 0; i < 32; i++) {
        NNSSndArcPlayerInfo *info = (NNSSndArcPlayerInfo *)NNS_SndArcGetPlayerInfo(i);
        if (info != NULL) {
            NNS_SndPlayerSetPlayableSeqCount(i, info->seqMax);
            NNS_SndPlayerSetAllocatableChannel(i, info->allocChBitFlag);
            if (info->heapSize != 0 && heap != NULL) {
                int j;
                for (j = 0; j < info->seqMax; j++) {
                    if (!NNS_SndPlayerCreateHeap(i, heap, info->heapSize)) {
                        return FALSE;
                    }
                }
            }
        }
    }
    return TRUE;
}

s32 NNS_SndArcPlayerStartSeq(s32 p0, s32 p1) {
    s32 t0 = (s32)NNS_SndArcGetSeqInfo(p1);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = StartSeq((void *)p0, *(u8 *)((u8 *)t0 + 0x9), *(u16 *)((u8 *)t0 + 0x4), *(u8 *)((u8 *)t0 + 0x8), (NNSSndArcStrmInfo *)t0, p1);
    return t1;
}

s32 NNS_SndArcPlayerStartSeqArc(s32 p0, s32 p1, s32 p2) {
    s32 t0 = (s32)NNS_SndArcGetSeqArcInfo(p1);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = NNS_SndArcGetFileAddress(*(u32 *)t0);
    if (t1 == 0) {
        return 0;
    }
    s32 t2 = (s32)NNSi_SndSeqArcGetSeqInfo((UnkStruct_020c93b8 *)t1, p2);
    if (t2 == 0) {
        return 0;
    }
    s32 t3 = StartSeqArc((void *)p0, *(u8 *)((u8 *)t2 + 0x9), *(u16 *)((u8 *)t2 + 0x4), *(u8 *)((u8 *)t2 + 0x8), (u8 *)t2, (u8 *)t1, p1, p2);
    return t3;
}

BOOL StartSeq(void *handle, int heapIdx, u32 bankIdx, int prio, NNSSndArcStrmInfo *info, int seqIdx) {
    UnkSeq_020c8044 *seq;
    void *bank;
    void *heap;
    void *p = NNSi_SndPlayerAllocSeqPlayer(handle, heapIdx, prio);
    if (p == NULL) {
        return FALSE;
    }
    heap = NNSi_SndPlayerAllocHeap(heapIdx, p);
    if (NNSi_SndArcLoadBank(bankIdx, 6, heap, 0, &bank) != 0) {
        ((void (*)(void *))NNSi_SndPlayerFreeSeqPlayer)(p);
        return FALSE;
    }
    if (NNSi_SndArcLoadSeq(seqIdx, 1, heap, 0, (void **)&seq) != 0) {
        ((void (*)(void *))NNSi_SndPlayerFreeSeqPlayer)(p);
        return FALSE;
    }
    ((void (*)(void *, void *, u32, void *))NNSi_SndPlayerStartSeq)(p, (u8 *)seq + seq->dataOfs, 0, bank);
    NNS_SndPlayerSetInitialVolume(handle, info->playerNo);
    NNS_SndPlayerSetChannelPriority(handle, info->flags);
    ((void (*)(void *, int))NNS_SndPlayerSetSeqNo)(handle, seqIdx);
    return TRUE;
}

BOOL StartSeqArc(void *handle, int idx, u32 bank, int prio, u8 *info, u8 *data, u32 g, u32 h) {
    u32 res;
    void *player = NNSi_SndPlayerAllocSeqPlayer(handle, idx, prio);
    if (player == 0) {
        return FALSE;
    }
    if (NNSi_SndArcLoadBank(bank, 6, NNSi_SndPlayerAllocHeap(idx, player), 0, (void **)&res) != 0) {
        ((void (*)(void *))NNSi_SndPlayerFreeSeqPlayer)(player);
        return FALSE;
    }
    ((void (*)(void *, void *, u32, u32))NNSi_SndPlayerStartSeq)(player, data + *(u32 *)(data + 0x18), *(u32 *)info, res);
    NNS_SndPlayerSetInitialVolume(handle, info[6]);
    NNS_SndPlayerSetChannelPriority(handle, info[7]);
    ((void (*)(void *, u32, u32))NNS_SndPlayerSetSeqArcNo)(handle, g, h);
    return TRUE;
}

#pragma thumb reset

