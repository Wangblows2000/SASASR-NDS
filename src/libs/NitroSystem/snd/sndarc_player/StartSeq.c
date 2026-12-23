#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x18];
    u32 dataOfs;
} UnkSeq_020c8044;

typedef struct {
    u8 pad0[6];
    u8 vol;
    u8 prio;
} UnkSeqInfo_020c8044;

void *NNSi_SndPlayerAllocSeqPlayer(void *handle, int heapIdx, int prio);
void *NNSi_SndPlayerAllocHeap(int heapIdx, void *player);
int NNSi_SndArcLoadBank(u32 bank, u32 flags, void *heap, u32 b, void **out);
int NNSi_SndArcLoadSeq(int idx, u32 flags, void *heap, u32 b, void **out);
void NNSi_SndPlayerFreeSeqPlayer(void *player);
void NNSi_SndPlayerStartSeq(void *player, void *data, u32 ofs, void *bank);
void NNS_SndPlayerSetInitialVolume(void *handle, u32 vol);
void NNS_SndPlayerSetChannelPriority(void *handle, u32 prio);
void NNS_SndPlayerSetSeqNo(void *handle, int idx);

BOOL StartSeq(void *handle, int heapIdx, u32 bankIdx, int prio, UnkSeqInfo_020c8044 *info, int seqIdx) {
    UnkSeq_020c8044 *seq;
    void *bank;
    void *heap;
    void *p = NNSi_SndPlayerAllocSeqPlayer(handle, heapIdx, prio);
    if (p == NULL) {
        return FALSE;
    }
    heap = NNSi_SndPlayerAllocHeap(heapIdx, p);
    if (NNSi_SndArcLoadBank(bankIdx, 6, heap, 0, &bank) != 0) {
        NNSi_SndPlayerFreeSeqPlayer(p);
        return FALSE;
    }
    if (NNSi_SndArcLoadSeq(seqIdx, 1, heap, 0, (void **)&seq) != 0) {
        NNSi_SndPlayerFreeSeqPlayer(p);
        return FALSE;
    }
    NNSi_SndPlayerStartSeq(p, (u8 *)seq + seq->dataOfs, 0, bank);
    NNS_SndPlayerSetInitialVolume(handle, info->vol);
    NNS_SndPlayerSetChannelPriority(handle, info->prio);
    NNS_SndPlayerSetSeqNo(handle, seqIdx);
    return TRUE;
}

#pragma thumb reset
