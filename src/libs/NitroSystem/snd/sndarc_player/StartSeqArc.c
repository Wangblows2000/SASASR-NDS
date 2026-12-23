#include <nitro/types.h>

#pragma thumb on

void *NNSi_SndPlayerAllocSeqPlayer(void *handle, int idx, int prio);
void *NNSi_SndPlayerAllocHeap(int idx, void *player);
int NNSi_SndArcLoadBank(u32 bank, u32 flags, void *heap, u32 b, u32 *c);
void NNSi_SndPlayerFreeSeqPlayer(void *player);
void NNSi_SndPlayerStartSeq(void *player, void *data, u32 ofs, u32 bank);
void NNS_SndPlayerSetInitialVolume(void *handle, u32 vol);
void NNS_SndPlayerSetChannelPriority(void *handle, u32 prio);
void NNS_SndPlayerSetSeqArcNo(void *handle, u32 a, u32 b);

BOOL StartSeqArc(void *handle, int idx, u32 bank, int prio, u8 *info, u8 *data, u32 g, u32 h) {
    u32 res;
    void *player = NNSi_SndPlayerAllocSeqPlayer(handle, idx, prio);
    if (player == 0) {
        return FALSE;
    }
    if (NNSi_SndArcLoadBank(bank, 6, NNSi_SndPlayerAllocHeap(idx, player), 0, &res) != 0) {
        NNSi_SndPlayerFreeSeqPlayer(player);
        return FALSE;
    }
    NNSi_SndPlayerStartSeq(player, data + *(u32 *)(data + 0x18), *(u32 *)info, res);
    NNS_SndPlayerSetInitialVolume(handle, info[6]);
    NNS_SndPlayerSetChannelPriority(handle, info[7]);
    NNS_SndPlayerSetSeqArcNo(handle, g, h);
    return TRUE;
}

#pragma thumb reset
