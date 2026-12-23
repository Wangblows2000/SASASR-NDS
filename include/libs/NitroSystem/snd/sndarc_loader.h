#ifndef LIBS_NITROSYSTEM_SND_SNDARC_LOADER_H
#define LIBS_NITROSYSTEM_SND_SNDARC_LOADER_H

#include <nitro/types.h>
#include "base.h"

typedef struct NNSSndArcWaveArcInfo NNSSndArcWaveArcInfo;
typedef struct SNDBankData SNDBankData;
typedef struct SNDInstData SNDInstData;
typedef struct SNDInstParam SNDInstParam;
typedef struct UnkWaveArc_020c7cd0 UnkWaveArc_020c7cd0;

struct NNSSndArcWaveArcInfo {
    /* 000 */ u32 fileId : 24;
    /* 000 */ u32 flags : 8;
};

struct SNDInstParam {
    /* 000 */ u16 wave[2];  /* wave index, wave archive slot (seg53 020c7efc reads both) */
    /* 004 */ u8 originalKey;
    /* 005 */ u8 attack;
    /* 006 */ u8 decay;
    /* 007 */ u8 sustain;
    /* 008 */ u8 release;
    /* 009 */ u8 pan;
};

struct SNDInstData {
    /* 000 */ u8 type;  /* SNDInstType */
    /* 001 */ u8 pad_1;
    /* 002 */ SNDInstParam param;
};

struct UnkWaveArc_020c7cd0 {
    u8 pad0[0x38];
    u32 numWaves;
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkWaveArc_020c7cd0 sWaveArcHeader;

s32 NNS_SndArcLoadSeq(s32 p0, s32 p1);
int NNSi_SndArcLoadSeq(int idx, u32 flags, void *heap, u32 b, void **out);
s32 NNSi_SndArcLoadBank(s32 no, u32 flags, void *heap, s32 a, void **pOut);
int NNSi_SndArcLoadWaveArc(int idx, u32 flags, void *heap, u32 b, void **out);
void *NNSi_SndArcLoadFile(u32 idx, void (*cb)(void *, u32, u32, u32), u32 arg0, u32 arg1, void *heap);
s32 LoadSeq(s32 p0, s32 p1, s32 p2);
s32 LoadBank(s32 p0, s32 p1, s32 p2);
s32 LoadWaveArc(s32 p0, s32 p1, s32 p2);
UnkWaveArc_020c7cd0 *LoadWaveArcTable(s32 no, void *heap, BOOL flag);
void func_020c7d98(s32 p0, s32 p1, s32 p2);
void SeqDisposeCallback(s32 p0, s32 p1, s32 p2, s32 p3);
void BankDisposeCallback(s32 p0, s32 p1, s32 p2, s32 p3);
void WaveArcDisposeCallback(s32 p0, s32 p1, s32 p2, s32 p3);
void WaveArcTableDisposeCallback(s32 p0, s32 p1, s32 p2, s32 p3);
void SingleWaveDisposeCallback(s32 p0, s32 p1, s32 p2, s32 p3);
BOOL LoadSingleWave(SNDBankData *arc, u32 idx, u32 fileIdx, void *heap);
BOOL LoadSingleWaves(void *arc, void *bank, u32 waveArc, u32 fileIdx, void *heap);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_SND_SNDARC_LOADER_H */
