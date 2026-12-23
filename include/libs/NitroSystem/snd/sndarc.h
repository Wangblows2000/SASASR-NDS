#ifndef LIBS_NITROSYSTEM_SND_SNDARC_H
#define LIBS_NITROSYSTEM_SND_SNDARC_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Resource/File.h"

typedef struct NNSSndArcFileInfo NNSSndArcFileInfo;
typedef struct SpeechQueueEntry SpeechQueueEntry;
typedef struct UnkArc_020c7328 UnkArc_020c7328;
typedef struct W44FatEntry W44FatEntry;
typedef struct W44Fat_NNS_SndArcGetBankInfo W44Fat_NNS_SndArcGetBankInfo;
typedef struct W44Fat_NNS_SndArcInit W44Fat_NNS_SndArcInit;
typedef struct W44Fat_NNS_SndArcInitOnMemory W44Fat_NNS_SndArcInitOnMemory;
typedef struct W44Fat_NNS_SndArcInitWithResult W44Fat_NNS_SndArcInitWithResult;
typedef struct W44FileID W44FileID;
typedef struct W44OfsTable W44OfsTable;
typedef struct W44StrmFile_NNS_SndArcGetBankInfo W44StrmFile_NNS_SndArcGetBankInfo;
typedef struct W44StrmFile_NNS_SndArcInit W44StrmFile_NNS_SndArcInit;
typedef struct W44StrmFile_NNS_SndArcInitOnMemory W44StrmFile_NNS_SndArcInitOnMemory;
typedef struct W44StrmFile_NNS_SndArcInitWithResult W44StrmFile_NNS_SndArcInitWithResult;
typedef struct W44Symb W44Symb;

struct NNSSndArcFileInfo {
    /* 000 */ u32 offset;  /* from the start of the archive */
    /* 004 */ u32 size;
    /* 008 */ void *mem;  /* address when loaded, else null */
    /* 00c */ u32 unk_c;  /* no access */
};

struct W44FileID {
    void *arc;
    u32 id;
};

struct W44FatEntry {
    u32 ofs;
    u32 size;
    void *data;
    u32 padc;
};

struct W44Fat_NNS_SndArcGetBankInfo {
    u8 pad0[8];
    u32 count;
    W44FatEntry entries[1];
};

struct W44OfsTable {
    u32 count;
    u32 ofs[1];
};

struct W44Symb {
    u8 pad0[8];
    u32 seqOfs;
    u32 bankOfs;
    u32 waveOfs;
    u32 playerOfs;
    u32 groupOfs;
    u32 player2Ofs;
    u32 strmOfs;
    u32 f24Ofs;
};

struct W44StrmFile_NNS_SndArcGetBankInfo {
    u8 pad0[0x10];
    u32 infoOfs;
    u8 pad14[4];
    u32 symbOfs;
    u8 pad1c[4];
    u32 fatOfs;
    u8 pad24[0xc];
    u32 opened;
    u8 file[0x48];
    W44FileID fileId;
    u32 f84;
    u32 f88;
    u32 f8c;
    W44Fat_NNS_SndArcGetBankInfo *fat;
    void *info;
    W44Symb *symb;
    u32 f9c;
};

struct W44Fat_NNS_SndArcInit {
    u8 pad0[8];
    u32 count;
    W44FatEntry entries[1];
};

struct W44StrmFile_NNS_SndArcInit {
    u8 pad0[0x10];
    u32 infoOfs;
    u8 pad14[4];
    u32 symbOfs;
    u8 pad1c[4];
    u32 fatOfs;
    u8 pad24[0xc];
    u32 opened;
    u8 file[0x48];
    SpeechQueueEntry fileId;
    u32 f84;
    u32 f88;
    u32 f8c;
    W44Fat_NNS_SndArcInit *fat;
    void *info;
    W44Symb *symb;
    u32 f9c;
};

struct W44Fat_NNS_SndArcInitOnMemory {
    u8 pad0[8];
    u32 count;
    NNSSndArcFileInfo entries[1];
};

struct W44StrmFile_NNS_SndArcInitOnMemory {
    u8 pad0[0x10];
    u32 infoOfs;
    u8 pad14[4];
    u32 symbOfs;
    u8 pad1c[4];
    u32 fatOfs;
    u8 pad24[0xc];
    u32 opened;
    u8 file[0x48];
    W44FileID fileId;
    u32 f84;
    u32 f88;
    u32 f8c;
    W44Fat_NNS_SndArcInitOnMemory *fat;
    void *info;
    W44Symb *symb;
    u32 f9c;
};

struct W44Fat_NNS_SndArcInitWithResult {
    u8 pad0[8];
    u32 count;
    W44FatEntry entries[1];
};

struct W44StrmFile_NNS_SndArcInitWithResult {
    u8 pad0[0x10];
    u32 infoOfs;
    u8 pad14[4];
    u32 symbOfs;
    u8 pad1c[4];
    u32 fatOfs;
    u8 pad24[0xc];
    u32 opened;
    u8 file[0x48];
    SpeechQueueEntry fileId;
    u32 f84;
    u32 f88;
    u32 f8c;
    W44Fat_NNS_SndArcInitWithResult *fat;
    void *info;
    W44Symb *symb;
    u32 f9c;
};

struct UnkArc_020c7328 {
    u8 pad0[0x10];
    u32 symbOfs;
    s32 symbSize;
    u32 fatOfs;
    s32 fatSize;
    u32 infoOfs;
    s32 infoSize;
    u8 pad28[0xc];
    u8 file[0x5c];
    void *info;
    void *symb;
    void *fat;
};

#ifdef __cplusplus
extern "C" {
#endif

extern W44StrmFile_NNS_SndArcGetBankInfo *sCurrent;

void NNS_SndArcInit(W44StrmFile_NNS_SndArcInit *p, const char *path, u32 a, u32 b);
BOOL NNS_SndArcInitWithResult(W44StrmFile_NNS_SndArcInitWithResult *p, const char *path, u32 a, u32 b);
BOOL SndArc_ReadHeaders(UnkArc_020c7328 *arc, void *heap, BOOL loadSymb);
void NNS_SndArcInitOnMemory(W44StrmFile_NNS_SndArcInitOnMemory *p, const void *data);
s32 NNS_SndArcSetCurrent(s32 p0);
s32 NNS_SndArcGetCurrent(void);
const char *NNS_SndArcGetSeqInfo(int idx);
const char *NNS_SndArcGetSeqArcInfo(int idx);
const char *NNS_SndArcGetBankInfo(int idx);
const char *NNS_SndArcGetWaveArcInfo(int idx);
const char *NNS_SndArcGetStrmInfo(int idx);
const char *NNS_SndArcGetPlayerInfo(int idx);
const char *NNS_SndArcGetStrmPlayerInfo(int idx);
s32 NNS_SndArcGetFileOffset(s32 p0);
s32 NNS_SndArcGetFileSize(s32 p0);
int NNS_SndArcReadFile(u32 idx, u8 *dst, int size, u32 ofs);
void SndArc_GetFileID(SpeechQueueEntry *out);
s32 NNS_SndArcGetFileAddress(s32 p0);
void NNS_SndArcSetFileAddress(s32 p0, s32 p1);
s32 SndArc_GetFilePath(void);
s32 SndArc_GetSeekCacheBuffer(void);
s32 SndArc_GetSeekCacheSize(void);
void InfoDisposeCallback(s32 p0, s32 p1, s32 p2);
void FatDisposeCallback(s32 p0, s32 p1, s32 p2);
void SymbolDisposeCallback(s32 p0, s32 p1, s32 p2);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_SND_SNDARC_H */
