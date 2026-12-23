#ifndef LIBS_NITROSDK_SND_SND_BANK_H
#define LIBS_NITROSDK_SND_SND_BANK_H

#include <nitro/types.h>
#include "base.h"

typedef struct SNDBankData SNDBankData;
typedef struct SNDBinaryBlockHeader SNDBinaryBlockHeader;
typedef struct SNDBinaryFileHeader SNDBinaryFileHeader;
typedef struct SNDWaveArc SNDWaveArc;
typedef struct SNDWaveArcLink SNDWaveArcLink;
typedef struct UnkIter_020d99f0 UnkIter_020d99f0;
typedef union UnkOut_020d99f0 UnkOut_020d99f0;
typedef struct W187Bank W187Bank;
typedef struct W187Pair W187Pair;

#define SND_BANK_TO_WAVEARC_MAX    4

struct SNDBinaryFileHeader {
    /* 000 */ char signature [4];
    /* 004 */ u16 byteOrder;
    /* 006 */ u16 version;
    /* 008 */ u32 fileSize;  /* used by seg53 as the end of the last wave */
    /* 00c */ u16 headerSize;
    /* 00e */ u16 dataBlocks;
};

struct SNDBinaryBlockHeader {
    /* 000 */ u32 kind;
    /* 004 */ u32 size;
};

struct SNDWaveArcLink {
    /* 000 */ struct SNDWaveArc *waveArc;
    /* 004 */ struct SNDWaveArcLink *next;  /* next bank slot that uses the same archive */
};

struct SNDBankData {
    /* 000 */ SNDBinaryFileHeader fileHeader;
    /* 010 */ SNDBinaryBlockHeader blockHeader;
    /* 018 */ SNDWaveArcLink waveArcLink[SND_BANK_TO_WAVEARC_MAX];
    /* 038 */ u32 instCount;
    /* 03c */ u32 instOffset[1];  /* bits 0..7 SNDInstType, bits 8..31 offset from the bank start */
};

struct SNDWaveArc {
    /* 000 */ SNDBinaryFileHeader fileHeader;
    /* 010 */ SNDBinaryBlockHeader blockHeader;
    /* 018 */ SNDWaveArcLink *topLink;  /* list of the bank slots that use this archive */
    /* 01c */ u32 reserved[7];  /* not used here */
    /* 038 */ u32 waveCount;
    /* 03c */ u32 waveOffset[1];  /* below 02000000: offset from the archive start, else address, 0: not loaded. seg53 020c7e6c reads a second table of file offsets at waveOffset[waveCount] */
};

struct W187Bank {
    u8 hdr[0x18];
    SNDWaveArcLink link[4];  /* 0x18 */
};

struct W187Pair {
    u32 a;
    u32 b;
};

union UnkOut_020d99f0 {
    struct {
        u8 type;
        u8 _1;
        u16 a, b, c, d, e;
    } h;
    struct {
        u16 a, b, c, d, e, f;
    } r;
};

struct UnkIter_020d99f0 {
    u32 blk;
    u32 sub;
};

#ifdef __cplusplus
extern "C" {
#endif

void SND_AssignWaveArc(W187Bank *bank, int index, SNDWaveArc *arc);
void SND_DestroyBank(W187Bank *bank);
void SND_DestroyWaveArc(SNDWaveArc *arc);
void SND_GetFirstInstDataPos(W187Pair *p);
BOOL SND_GetNextInstData(const SNDBankData *o, UnkOut_020d99f0 *out, UnkIter_020d99f0 *it);
s32 SND_GetWaveDataCount(u8 *p0);
void SND_SetWaveDataAddress(SNDBankData *p, u32 idx, u32 val);
void *SND_GetWaveDataAddress(SNDBankData *p, u32 idx);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_SND_SND_BANK_H */
