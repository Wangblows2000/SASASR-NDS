#ifndef LIBS_NITROSYSTEM_SND_STREAM_H
#define LIBS_NITROSYSTEM_SND_STREAM_H

#include <nitro/types.h>
#include "base.h"

typedef struct ChVolHi ChVolHi;
typedef struct NNSSndStrm NNSSndStrm;
typedef struct UnkStrm_020c6d58 UnkStrm_020c6d58;
typedef struct W44ChVol W44ChVol;
typedef struct W44Strm W44Strm;
typedef struct W44StrmFlags W44StrmFlags;

struct W44StrmFlags {
    int active : 1;
    int started : 1;
    int rest : 30;
};

struct W44Strm {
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
};

struct ChVolHi {
    s32 vol;
    u32 next;
};

struct W44ChVol {
    u32 f0;
    s32 vol;
};

struct UnkStrm_020c6d58 {
    u8 pad0[0x28];
    s32 fmt;
    int active : 1;
    u32 blkSize;
    u32 interval;
    void *cb;
    void *arg;
    u32 f40;
    u32 f44;
    s32 alarm;
    u8 pad4c[4];
    s32 numCh;
    u8 ch[4];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u32 sInitialized_stream;
extern u8 sStrmList[];
extern void *sBuffer_stream[];
extern W44ChVol sStrmChannel[];
extern ChVolHi data_02126cdc[];

void NNS_SndStrmInit(W44Strm *s);
BOOL NNS_SndStrmAllocChannel(NNSSndStrm *s, int n, const u8 *chs);
void NNS_SndStrmFreeChannel(u8 *p0);
BOOL NNS_SndStrmSetup(UnkStrm_020c6d58 *s, s32 fmt, u8 *buf, u32 bufSize, u32 rate, u32 interval, void *cb, void *arg);
void NNS_SndStrmStart(u8 *p0);
void NNS_SndStrmStop(u8 *p0);
void NNS_SndStrmSetVolume(W44Strm *s, s32 vol);
void NNS_SndStrmSetChannelVolume(NNSSndStrm *s, int ch, s32 vol);
void NNS_SndStrmSetChannelPan(u8 *p0, s32 p1, s32 p2);
void ForceStopStrm_stream(W44Strm *s);
void ShutdownStrm(u8 *p0);
void AlarmCallback_stream(s32 p0);
void StrmCallback_stream(W44Strm *s, void *arg);
void BeginSleep_stream(u8 *p0);
void EndSleep_stream(W44Strm *s);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_SND_STREAM_H */
