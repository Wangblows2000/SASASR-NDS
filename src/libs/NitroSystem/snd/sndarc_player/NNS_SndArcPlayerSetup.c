#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 count;
    u8 pad1;
    u16 max;
    u32 size;
} UnkHeapInfo_020c7f68;

void NNS_SndArcGetCurrent(void);
UnkHeapInfo_020c7f68 *NNS_SndArcGetPlayerInfo(int idx);
void NNS_SndPlayerSetPlayableSeqCount(int idx, u32 count);
void NNS_SndPlayerSetAllocatableChannel(int idx, u32 max);
BOOL NNS_SndPlayerCreateHeap(u32 idx, void *heap, u32 size);

BOOL NNS_SndArcPlayerSetup(void *heap) {
    int i;
    NNS_SndArcGetCurrent();
    for (i = 0; i < 32; i++) {
        UnkHeapInfo_020c7f68 *info = NNS_SndArcGetPlayerInfo(i);
        if (info != NULL) {
            NNS_SndPlayerSetPlayableSeqCount(i, info->count);
            NNS_SndPlayerSetAllocatableChannel(i, info->max);
            if (info->size != 0 && heap != NULL) {
                int j;
                for (j = 0; j < info->count; j++) {
                    if (!NNS_SndPlayerCreateHeap(i, heap, info->size)) {
                        return FALSE;
                    }
                }
            }
        }
    }
    return TRUE;
}

#pragma thumb reset
