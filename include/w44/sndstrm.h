#ifndef W44_SNDSTRM_H
#define W44_SNDSTRM_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u32 f0;
    s32 vol;
} W44ChVol;

extern W44ChVol sStrmChannel[];

typedef struct {
    int active : 1;
    int started : 1;
    int rest : 30;
} W44StrmFlags;

typedef struct {
    u8 pad0[8];
    void (*func0)(void *);
    void *arg0;
    u8 pad10[0x18 - 0x10];
    void (*func1)(void *);
    void *arg1;
    u8 pad20[0x28 - 0x20];
    u32 format;
    W44StrmFlags flags;
    u32 bufSize;
    int numBlocks;
    void (*cb)(void *arg, int numCh, void *bufs, u32 blkSize, u32 format, void *cbArg);
    void *cbArg;
    int curBlock;
    s32 vol;
    int alarm;
    u32 chMask;
    int numCh;
    u8 ch[16];
} W44Strm;

s32 SND_CalcChannelVolume(s32 db);
void SND_SetChannelVolume(u32 mask, u32 vol, s32 shift);

#ifdef __cplusplus
}
#endif

#endif
