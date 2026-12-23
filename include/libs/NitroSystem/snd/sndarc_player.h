#ifndef LIBS_NITROSYSTEM_SND_SNDARC_PLAYER_H
#define LIBS_NITROSYSTEM_SND_SNDARC_PLAYER_H

#include <nitro/types.h>
#include "base.h"

typedef struct NNSSndArcPlayerInfo NNSSndArcPlayerInfo;
typedef struct NNSSndArcStrmInfo NNSSndArcStrmInfo;

struct NNSSndArcPlayerInfo {
    /* 000 */ u8 seqMax;  /* playable sequences, also number of heaps */
    /* 001 */ u8 pad_1;
    /* 002 */ u16 allocChBitFlag;  /* allocatable channels */
    /* 004 */ u32 heapSize;  /* 0 = no heaps */
};

#ifdef __cplusplus
extern "C" {
#endif

BOOL NNS_SndArcPlayerSetup(void *heap);
s32 NNS_SndArcPlayerStartSeq(s32 p0, s32 p1);
s32 NNS_SndArcPlayerStartSeqArc(s32 p0, s32 p1, s32 p2);
BOOL StartSeq(void *handle, int heapIdx, u32 bankIdx, int prio, NNSSndArcStrmInfo *info, int seqIdx);
BOOL StartSeqArc(void *handle, int idx, u32 bank, int prio, u8 *info, u8 *data, u32 g, u32 h);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_SND_SNDARC_PLAYER_H */
