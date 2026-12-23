#ifndef LIBS_NITROSYSTEM_SND_SNDARC_STREAM_H
#define LIBS_NITROSYSTEM_SND_SNDARC_STREAM_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/spi/pm.h"
#include "libs/NitroSystem/fnd/list.h"
#include "libs/NitroSystem/snd/fader.h"
#include "libs/NitroSystem/snd/types.h"

typedef struct NNSFndLink NNSFndLink;
typedef struct NNSFndList NNSFndList;
typedef struct NNSSndArcBankInfo NNSSndArcBankInfo;
typedef struct NNSSndArcOffsetTable NNSSndArcOffsetTable;
typedef struct NNSSndArcSeqArcInfo NNSSndArcSeqArcInfo;
typedef struct NNSSndArcSeqInfo NNSSndArcSeqInfo;
typedef struct NNSSndArcStrmCallbackInfo NNSSndArcStrmCallbackInfo;
typedef struct NNSSndArcStrmCallbackParam NNSSndArcStrmCallbackParam;
typedef struct NNSSndArcStrmInfo NNSSndArcStrmInfo;
typedef struct NNSSndArcStrmPlayerInfo NNSSndArcStrmPlayerInfo;
typedef struct NNSSndFader NNSSndFader;
typedef struct NNSSndHeapBlock NNSSndHeapBlock;
typedef struct NNSSndHeapSection NNSSndHeapSection;
typedef struct NNSSndSeqArc NNSSndSeqArc;
typedef struct NNSSndSeqArcSeqInfo NNSSndSeqArcSeqInfo;
typedef struct NNSSndSeqParam NNSSndSeqParam;
typedef struct NNSSndStrm NNSSndStrm;
typedef struct NNSSndStrmHandle NNSSndStrmHandle;
typedef struct NNSSndStrmPlayer NNSSndStrmPlayer;
typedef struct PMSleepCallbackInfo PMSleepCallbackInfo;
typedef struct SNDInstPos SNDInstPos;
typedef struct SNDSeqData SNDSeqData;
typedef struct SNDStrmParam SNDStrmParam;
typedef struct SndAdpcmState SndAdpcmState;
typedef struct SndArcStrmState SndArcStrmState;
typedef struct SndMainState SndMainState;
typedef struct SndResourceLocks SndResourceLocks;
typedef struct SndStrmChannel SndStrmChannel;
typedef struct SndStrmCommand SndStrmCommand;
typedef struct SndStrmThread SndStrmThread;
typedef struct UnkInfo_020c8b5c UnkInfo_020c8b5c;
typedef struct UnkKey_020c8b5c UnkKey_020c8b5c;
typedef struct UnkNode_020c8990 UnkNode_020c8990;
typedef struct UnkStrm_020c8b5c UnkStrm_020c8b5c;
typedef struct UnkStrm_02127200 UnkStrm_02127200;

#define NNS_SND_PLAYER_NUM      32        /* players of the archive */
#define NNS_SND_SEQ_PLAYER_NUM  16        /* sequence players of the ARM7 */
#define NNS_SND_ARC_WAVEARC_SINGLE_LOAD 1 /* load only the table, then single waves of the bank */
#define NNS_SND_ARC_STRM_FORCE_STEREO 1   /* a mono stream plays on two channels */
#define NNS_SND_STRM_PLAYER_NUM   4
#define STRM_COMMAND_NUM          8
#define STRM_CHANNEL_BUFFER_SIZE  0x800   /* bytes per channel of a stream player */
#define STRM_MAX_CHANNELS         6
#define STRM_INTERVAL             4       /* blocks given to NNS_SndStrmSetup */

typedef enum SndSeqPlayerState {
    SEQ_PLAYER_STATE_STOP = 0,
    SEQ_PLAYER_STATE_PLAY = 1,
    SEQ_PLAYER_STATE_FADEOUT = 2
} SndSeqPlayerState;

typedef enum SndSeqType {
    SEQ_TYPE_INVALID = 0,
    SEQ_TYPE_SEQ = 1,
    SEQ_TYPE_SEQARC = 2
} SndSeqType;

typedef enum NNSSndArcLoadFlag {
    NNS_SND_ARC_LOAD_SEQ = 1,
    NNS_SND_ARC_LOAD_BANK = 2,
    NNS_SND_ARC_LOAD_WAVE = 4,
    NNS_SND_ARC_LOAD_ALL = 255
} NNSSndArcLoadFlag;

typedef enum NNSSndArcLoadResult {
    NNS_SND_ARC_LOAD_SUCCESS = 0,
    NNS_SND_ARC_LOAD_ERROR_INVALID_SEQ_NO = 2,
    NNS_SND_ARC_LOAD_ERROR_INVALID_BANK_NO = 4,
    NNS_SND_ARC_LOAD_ERROR_INVALID_WAVEARC_NO = 5,
    NNS_SND_ARC_LOAD_ERROR_FAILED_LOAD_SEQ = 6,
    NNS_SND_ARC_LOAD_ERROR_FAILED_LOAD_BANK = 8,
    NNS_SND_ARC_LOAD_ERROR_FAILED_LOAD_WAVE = 9
} NNSSndArcLoadResult;

typedef enum SndStrmDataFormat {
    STRM_DATA_PCM8 = 0,
    STRM_DATA_PCM16 = 1,
    STRM_DATA_ADPCM = 2
} SndStrmDataFormat;

typedef enum NNSSndArcStrmCallbackStatus {
    NNS_SND_ARC_STRM_CALLBACK_DATA_END = 0
} NNSSndArcStrmCallbackStatus;

struct NNSSndArcBankInfo {
    /* 000 */ u32 fileId;
    /* 004 */ u16 waveArcNo[4];
};

struct NNSSndArcOffsetTable {
    /* 000 */ u32 count;
    /* 004 */ u32 offset[];
};

struct NNSSndArcSeqArcInfo {
    /* 000 */ u32 fileId;
};

struct NNSSndSeqParam {
    /* 000 */ u16 bankNo;
    /* 002 */ u8 volume;  /* initial volume */
    /* 003 */ u8 channelPrio;
    /* 004 */ u8 playerPrio;
    /* 005 */ u8 playerNo;
    /* 006 */ u16 unk_6;
};

struct NNSSndArcSeqInfo {
    /* 000 */ u32 fileId;
    /* 004 */ NNSSndSeqParam param;
};

struct NNSSndArcStrmCallbackInfo {
    /* 000 */ s32 playerNo;
    /* 004 */ s32 strmNo;
};

struct NNSSndArcStrmCallbackParam {
    /* 000 */ s32 strmNo;
    /* 004 */ u32 offset;
};

struct NNSSndArcStrmInfo {
    /* 000 */ u32 fileId;  /* read as a whole word here */
    /* 004 */ u8 volume;  /* 0..127 */
    /* 005 */ u8 playerPrio;
    /* 006 */ u8 playerNo;
    /* 007 */ u8 flags;  /* NNS_SND_ARC_STRM_FORCE_STEREO */
};

struct NNSSndArcStrmPlayerInfo {
    /* 000 */ u8 numChannels;
    /* 001 */ u8 chNoList[];  /* hardware channels; code can store 6 */
};

typedef void (*NNSSndHeapDisposeCallback)(void *mem, u32 size, u32 data1, u32 data2);

struct NNSSndHeapBlock {
    /* 000 */ NNSFndLink link;
    /* 008 */ u32 size;  /* requested size */
    /* 00c */ NNSSndHeapDisposeCallback callback;  /* may be null */
    /* 010 */ u32 data1;
    /* 014 */ u32 data2;
    /* 018 */ u8 pad_18[8];
    /* 020 */ u8 buffer[];  /* aligned to 0x20 */
};

struct NNSSndHeapSection {
    /* 000 */ NNSFndList blockList;  /* link offset 0 */
    /* 00c */ NNSFndLink link;
};

struct NNSSndSeqArcSeqInfo {
    /* 000 */ u32 offset;
    /* 004 */ NNSSndSeqParam param;
};

struct NNSSndSeqArc {
    /* 000 */ u8 header[0x18];
    /* 018 */ u32 baseOffset;  /* sequence data */
    /* 01c */ u32 count;
    /* 020 */ NNSSndSeqArcSeqInfo info[];
};

struct NNSSndStrmHandle {
    /* 000 */ struct NNSSndStrmPlayer *player;
};

struct SNDStrmParam {
    /* 000 */ u8 format;  /* SndStrmDataFormat */
    /* 001 */ u8 loopFlag;
    /* 002 */ u8 numChannels;
    /* 003 */ u8 pad_3;
    /* 004 */ u16 sampleRate;
    /* 006 */ u16 timer;  /* divided by 32; given to NNS_SndStrmSetup */
    /* 008 */ u32 loopStart;  /* sample */
    /* 00c */ u32 loopEnd;  /* sample; used as length */
    /* 010 */ u32 dataOffset;
    /* 014 */ u32 numBlocks;
    /* 018 */ u32 blockSize;  /* 0x18 bytes per channel */
    /* 01c */ u32 blockSamples;
    /* 020 */ u32 lastBlockSize;
    /* 024 */ u32 lastBlockSamples;
};

struct SndAdpcmState {
    /* 000 */ s16 value;
    /* 002 */ u8 index;
    /* 003 */ u8 pad_3;
};

typedef BOOL (*NNSSndArcStrmCallback)(NNSSndArcStrmCallbackStatus status, const NNSSndArcStrmCallbackInfo *info,
                                      NNSSndArcStrmCallbackParam *param, void *arg);

struct NNSSndStrmPlayer {
    /* 000 */ NNSSndStrm stream;
    /* 064 */ u8 file[0x48];  /* FSFile */
    /* 0ac */ u32 dataBase;  /* offset in the archive file, or address for a stream in memory */
    /* 0b0 */ u8 fileHeader[0x10];  /* the 0x40 bytes from here are read from the stream file */
    /* 0c0 */ u8 blockHeader[8];
    /* 0c8 */ SNDStrmParam info;
    /* 0f0 */ NNSSndFader fader;
    /* 100 */ SndAdpcmState adpcm[STRM_MAX_CHANNELS];
    /* 118 */ s32 activeFlag : 1;  /* bit 0 player is in use */
    /* 118 */ s32 startFlag : 1;  /* bit 1 stream runs */
    /* 118 */ s32 startRequest : 1;  /* bit 2 start when prepared (NNS_SndArcStrmStartPrepared) */
    /* 118 */ s32 fadeStopFlag : 1;  /* bit 3 stop when the fader ends */
    /* 118 */ s32 seekFlag : 1;  /* bit 4 ADPCM start inside a block: decode up to the position first */
    /* 118 */ s32 dataEndFlag : 1;  /* bit 5 no more data, fill with silence */
    /* 118 */ s32 monoFlag : 1;  /* bit 6 one output channel */
    /* 11c */ s32 dataEndCounter;  /* starts at 4, counts filled blocks after the data end, 0 stops the player */
    /* 120 */ BOOL preparedFlag;  /* first fill done by the thread */
    /* 124 */ s32 commandCount;  /* fill commands waiting, at most 2 */
    /* 128 */ s32 allocChannelCount;
    /* 12c */ u8 numAllocChannels;  /* from NNSSndArcStrmPlayerInfo */
    /* 12d */ u8 pad_12d;
    /* 12e */ u8 channelNo[STRM_MAX_CHANNELS];
    /* 134 */ void *buffer;  /* null: player cannot be used */
    /* 138 */ u32 bufSize;  /* numAllocChannels * 0x800 */
    /* 13c */ NNSSndStrmCallback callback;  /* called after each fill, null here */
    /* 140 */ void *callbackArg;
    /* 144 */ NNSSndArcStrmCallback arcStrmCallback;  /* asked for the next stream at data end, null here */
    /* 148 */ void *arcStrmCallbackArg;
    /* 14c */ s32 strmNo;
    /* 150 */ s32 playerNo;  /* array index */
    /* 154 */ NNSSndStrmHandle *handle;
    /* 158 */ s32 prio;  /* 0 while fading out */
    /* 15c */ s32 volume;  /* 0..127 from the stream info */
    /* 160 */ s32 extVolume;  /* 0..127, always 0x7f here */
    /* 164 */ s32 curVolume;  /* last volume sent, in 0.1 dB */
    /* 168 */ u32 curSample;  /* next sample to read */
    /* 16c */ BOOL (*openFunc)(struct NNSSndStrmPlayer *player, u32 fileId);
    /* 170 */ void (*closeFunc)(struct NNSSndStrmPlayer *player);
    /* 174 */ s32 (*readFunc)(struct NNSSndStrmPlayer *player, void *buffer, s32 size, u32 offset);
    /* 178 */ void (*cancelFunc)(struct NNSSndStrmPlayer *player);
};

struct SNDInstPos {
    /* 000 */ u32 program;
    /* 004 */ u32 index;
};

struct SNDSeqData {
    /* 000 */ u8 header[0x18];
    /* 018 */ u32 baseOffset;
};

struct SndArcStrmState {
    /* 000 */ BOOL initialized;
    /* 004 */ SndStrmThread *prepareThread;  /* sPrepareThread, never set here */
    /* 008 */ u8 *decodeBuffer;  /* 0x08 -> sDecodeBuffer, 0x200 bytes */
};

struct SndMainState {
    /* 000 */ s8 curDriverInfo;  /* set to -1 by NNS_SndInit, never read (sCurDriverInfo) */
    /* 001 */ u8 pad_1[3];
    /* 004 */ BOOL driverInfoFirstFlag;  /* set to 1, never read (sDriverInfoFirstFlag) */
    /* 008 */ u32 unk_8;  /* no access */
    /* 00c */ BOOL initialized;  /* guard of NNS_SndInit */
    /* 010 */ PMSleepCallbackInfo preSleepCallback;  /* 0x10 = 0x02126384, BeginSleep */
    /* 020 */ PMSleepCallbackInfo postSleepCallback;  /* 0x20 = 0x02126394, EndSleep */
};

struct SndResourceLocks {
    /* 000 */ u32 captureLock;  /* one bit per capture unit */
    /* 004 */ u32 alarmLock;  /* one bit per alarm, 8 alarms */
    /* 008 */ u32 channelLock;  /* one bit per hardware channel */
};

struct SndStrmChannel {
    /* 000 */ void *buffer;
    /* 004 */ s32 volume;  /* 0x04 = 0x02126cdc, in 0.1 dB, added to the stream volume */
};

struct SndStrmCommand {
    /* 000 */ NNSFndLink link;  /* in sFreeCommandList or SndStrmThread.commandList */
    /* 008 */ NNSSndStrmPlayer *player;
    /* 00c */ NNSSndStrmCallbackStatus status;
    /* 010 */ s32 numChannels;
    /* 014 */ void *buffer[STRM_MAX_CHANNELS];
    /* 02c */ u32 len;  /* 0x2c bytes per channel */
};

struct SndStrmThread {
    /* 000 */ u8 thread[0xc0];  /* OSThread */
    /* 0c0 */ u8 stack[0x1000];
    /* 10c0 */ u8 queue[8];  /* OSThreadQueue */
    /* 10c8 */ u8 mutex[0x18];  /* OSMutex = 0x021288b8, held while a command runs */
    /* 10e0 */ NNSFndList commandList;  /* 0x10e0 = 0x021288d0 */
};

struct UnkStrm_02127200 {
    u8 pad0[0x118];
    int b0 : 1; /* 0x118 bit0: allocated */
    int b1 : 1; /* bit1 */
    int b2 : 1; /* bit2 */
    u8 pad11c[0x128 - 0x11c];
    s32 n128;   /* 0x128 */
    u8 len;     /* 0x12c */
    u8 pad12d;
    u8 name[6]; /* 0x12e */
    void *buf;  /* 0x134 */
    u32 size;   /* 0x138 */
    u8 pad13c[0x154 - 0x13c];
    struct UnkStrm_02127200 **handle; /* 0x154 */
    s32 prio;   /* 0x158 */
    u8 pad15c[0x178 - 0x15c];
    void (*cb)(struct UnkStrm_02127200 *); /* 0x178 */
};

struct UnkInfo_020c8b5c {
    u32 data;
    u32 len;
};

struct UnkKey_020c8b5c {
    u32 id;
    u32 pos;
};

typedef BOOL (*UnkReqFunc_020c8b5c)(u32 mode, UnkKey_020c8b5c *key, UnkInfo_020c8b5c *info, u32 arg);

typedef void (*UnkStopFunc_020c8b5c)(UnkStrm_020c8b5c *s);

typedef BOOL (*UnkSetupFunc_020c8b5c)(UnkStrm_020c8b5c *s, u32 hdr);

struct UnkStrm_020c8b5c {
    u8 pad0[0xc8];
    u8 format;
    u8 padc9[3];
    u16 rate;
    u8 padce[0x4a];
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
    u32 loop : 1;
    u32 pending : 1;
    u8 pad11c[0x28];
    UnkReqFunc_020c8b5c reqFunc;
    u32 reqArg;
    u32 cur;
    u32 id;
    u8 pad154[0x14];
    u32 loopLen;
    UnkSetupFunc_020c8b5c setup;
    UnkStopFunc_020c8b5c stop;
};

struct UnkNode_020c8990 {
    u8 pad0[8];
    u8 *owner;
};

#ifdef __cplusplus
extern "C" {
#endif

extern const s8 kAdpcmIndexTable[];
extern const s16 kAdpcmStepTable[];
extern u8 *sState_sndarc_stream[];
extern u8 sFreeCommandList[];
extern u8 sDecodeBufferMutex[];
extern u8 sCommandBuffer[8][48];
extern u8 sDecodeBuffer[];
extern UnkStrm_02127200 sStrmPlayer[];
extern u8 sStrmThread[];
extern u8 data_021288b8[];
extern u8 data_021288d0[];

void NNS_SndArcStrmInit(s32 a0, s32 a1);
BOOL NNS_SndArcStrmSetupPlayer(void *heap);
s32 NNS_SndArcStrmPrepare(s32 p0, s32 p1, s32 p2);
void NNS_SndArcStrmStartPrepared(u8 **p);
s32 NNS_SndArcStrmStart(s32 p0, s32 p1, s32 p2);
void NNS_SndArcStrmStop(void **p, s32 a);
void NNS_SndArcStrmSetChannelVolume(void **p, s32 a, s32 i);
void NNS_SndStrmHandleInit(u8 *p0);
void NNS_SndStrmHandleRelease(u8 *p0);
u32 NNS_SndArcStrmGetCurrentPlayingPos(u8 **p);
u32 NNS_SndArcStrmGetTimeLength(u8 **p);
void NNSi_SndArcStrmMain(void);
UnkStrm_02127200 *AllocPlayer(UnkStrm_02127200 **handle, int idx, s32 prio);
void FreePlayer(UnkStrm_02127200 *e);
BOOL ArcStrm_Prepare(void *handle, NNSSndArcStrmInfo *info, int idx, s32 prio, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9);
void ArcStrm_Stop(s32 p0, s32 p1);
void ForceStopStrm_sndarc_stream(UnkStrm_02127200 *e);
void ShutdownPlayer_sndarc_stream(s32 p0);
s32 AllocChannel(s32 p0, s32 p1, s32 p2);
void FreeChannel(s32 p0);
void StrmThread_Init(u8 *o, u32 prio);
void RemoveCommandByPlayer(void *list, void *owner);
UnkNode_020c8990 *StrmThread_PopCommand(void *list);
s32 AllocCommandBuffer(void);
void FreeCommandBuffer(s32 p0);
void ArcStrm_BufferDisposeCallback(void *buf, u32 a, UnkStrm_02127200 *e);
void ArcStrm_StreamCallback(s32 type, s32 num, const u32 *items, s32 arg, s32 unused, NNSSndStrmPlayer *owner);
void ArcStrm_ChangeStrm(UnkStrm_020c8b5c *s);
void ArcStrm_FillBuffers(SndStrmCommand *node);
void ArcStrm_SetSourceFuncs(s32 p0, s32 p1);
BOOL ArcStrm_OpenFile(u8 *o, u32 idx);
void ArcStrm_CloseFile(s32 p0);
void ArcStrm_ReadFile(s32 p0, s32 p1, s32 p2, s32 p3);
void ArcStrm_CancelFile(s32 p0);
s32 ArcStrm_OpenMemory(s32 p0, s32 p1);
void ArcStrm_CloseMemory(void);
s32 ArcStrm_ReadMemory(s32 p0, s32 p1, s32 p2, s32 p3);
void ArcStrm_CancelMemory(void);
void StrmThread_Proc(u8 *o);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_SND_SNDARC_STREAM_H */
