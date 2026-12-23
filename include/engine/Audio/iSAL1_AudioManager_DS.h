#ifndef ENGINE_AUDIO_ISAL1_AUDIOMANAGER_DS_H
#define ENGINE_AUDIO_ISAL1_AUDIOMANAGER_DS_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Audio/iSAL1_Item.h"
#include "engine/Audio/types.h"
#include "engine/Resource/ResourceManager.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSystem/snd/player.h"
#include "libs/NitroSystem/snd/sndarc.h"

typedef struct ChannelData_Exp_NDS ChannelData_Exp_NDS;
typedef struct FSFileID FSFileID;
typedef struct NNSSndArc NNSSndArc;
typedef struct NNSSndArcFat NNSSndArcFat;
typedef struct NNSSndArcFileInfo NNSSndArcFileInfo;
typedef struct NNSSndArcHeader NNSSndArcHeader;
typedef struct NNSSndArcInfo NNSSndArcInfo;
typedef struct NNSSndHandle NNSSndHandle;
typedef struct SNDWaveParam SNDWaveParam;
typedef struct Statics_020ebf84 Statics_020ebf84;
typedef struct UnkDst_02059fd8 UnkDst_02059fd8;
typedef struct UnkEntry_02059d0c UnkEntry_02059d0c;
typedef struct UnkEntry_02059f38 UnkEntry_02059f38;
typedef struct UnkObj59_w17 UnkObj59_w17;
typedef struct UnkObj_02059a40 UnkObj_02059a40;
typedef struct UnkObj_02059a60 UnkObj_02059a60;
typedef struct UnkObj_02059a84 UnkObj_02059a84;
typedef struct UnkObj_w17 UnkObj_w17;
typedef struct UnkOwner_02059cac_iSAL1_AudioManager_DS_unk_02059cac UnkOwner_02059cac_iSAL1_AudioManager_DS_unk_02059cac;
typedef struct UnkSrc_02059fd8 UnkSrc_02059fd8;
typedef struct UnkStruct_02059db4 UnkStruct_02059db4;
typedef struct UnkSub_02059fd8 UnkSub_02059fd8;
typedef struct iSAL0_List iSAL0_List;
typedef struct iSAL1_AudioManager_DS iSAL1_AudioManager_DS;
typedef struct iSAL1_Item iSAL1_Item;

#define ISAL_RANDOM_FLAG_ATTN  0x1
#define ISAL_RANDOM_FLAG_FREQ  0x2
#define ISAL_RANDOM_FLAG_PAN   0x4
#define ISAL_RANDOM_FLAG_DELAY 0x8        /* stored, never used */
#define ISAL_NUM_PARAMETERS     8
#define ISAL_NUM_XFADE_POINTS   4
#define ISAL_ENTRY_AT_FRONT     (-1)          /* SounderGroup_AddEntry position */
#define ISAL_ENTRY_AT_END       0x7fffffff
#define ISAL_DS_CHANNEL_TIMER_CLOCK 0xffb0ff  /* 33513982 / 2 Hz */
#define ISAL_DS_SEQ_HEAP_SIZE   0x20800
#define ISAL_DS_STREAM_HEAP_SIZE 0x8000
#define ISAL_DS_NUM_CHANNELS    8             /* size of the channel list; hardware channels 8..15 */

typedef enum iSALStreamerState {
    ISAL_STREAMER_FREE = 0,
    ISAL_STREAMER_ACQUIRED = 1,
    ISAL_STREAMER_STOPPED = 2,
    ISAL_STREAMER_STARTING = 3,
    ISAL_STREAMER_PLAYING = 4,
    ISAL_STREAMER_STATE_5 = 5,
    ISAL_STREAMER_STATE_6 = 6,
    ISAL_STREAMER_STATE_7 = 7,
    ISAL_STREAMER_PREPARED = 8,
    ISAL_STREAMER_STATE_9 = 9,
    ISAL_STREAMER_STATE_10 = 10
} iSALStreamerState;

typedef enum iSALNoiseState {
    ISAL_NOISE_STOPPED = 0,
    ISAL_NOISE_PLAYING = 1,
    ISAL_NOISE_PAUSED = 2
} iSALNoiseState;

typedef enum iSALVoiceKind {
    ISAL_VOICE_NONE = 0,
    ISAL_VOICE_CHANNEL = 1,
    ISAL_VOICE_STREAMER = 2
} iSALVoiceKind;

typedef enum iSALRandomType {
    ISAL_RANDOM_ATTN = 0,
    ISAL_RANDOM_FREQ = 1,
    ISAL_RANDOM_PAN = 2,
    ISAL_RANDOM_DELAY = 3
} iSALRandomType;

typedef enum iSALPerfType {
    ISAL_PERF_XFADE = 0,
    ISAL_PERF_RANDOM = 1,
    ISAL_PERF_SEQUENCE = 2,
    ISAL_PERF_DELAY = 3,
    ISAL_PERF_CHAIN = 4,
    ISAL_PERF_INDEX = 5
} iSALPerfType;

typedef enum iSALRandomMode {
    ISAL_RANDOM_PURE = 0,
    ISAL_RANDOM_SHUFFLE = 1
} iSALRandomMode;

typedef enum iSALIndexType {
    ISAL_INDEX_INDEX = 0,
    ISAL_INDEX_PERCENT = 1
} iSALIndexType;

struct ChannelData_Exp_NDS {
    /* 000 */ void *vtable;
    /* 004 */ u32 typeId;  /* StringKey "ChannelData_Exp_NDS" */
    /* 008 */ u32 unk_08;  /* set to 0 */
};

struct NNSSndArcHeader {
    /* 000 */ u8 fileHeader[0x10];  /* SNDBinaryFileHeader, 'SDAT' */
    /* 010 */ u32 symbolDataOffset;
    /* 014 */ u32 symbolDataSize;  /* 0 if the file has no names */
    /* 018 */ u32 infoOffset;
    /* 01c */ u32 infoSize;
    /* 020 */ u32 fatOffset;
    /* 024 */ u32 fatSize;
    /* 028 */ u32 fileImageOffset;
    /* 02c */ u32 fileImageSize;
};

struct NNSSndArc {
    /* 000 */ NNSSndArcHeader header;  /* (off.) */
    /* 030 */ BOOL file_open;  /* (off.) 0 for an archive in memory */
    /* 034 */ u8 file[0x48];  /* (off.) FSFile */
    /* 07c */ FSFileID fileId;  /* (off.) */
    /* 084 */ const char *filePath;  /* path if the file has no id; only cleared here */
    /* 088 */ void *seekCacheBuffer;  /* tentative, only cleared here */
    /* 08c */ void *seekCacheSize;  /* tentative, only cleared here */
    /* 090 */ NNSSndArcFat *fat;  /* (off.) */
    /* 094 */ void *symbol;  /* (off.) SYMB block or null */
    /* 098 */ NNSSndArcInfo *info;  /* (off.) */
    /* 09c */ u32 loadBlockSize;  /* chunk of NNS_SndArcReadFile, 0 = whole file */
};

struct NNSSndArcFat {
    /* 000 */ u8 blockHeader[8];  /* 'FAT ' and size */
    /* 008 */ u32 count;
    /* 00c */ NNSSndArcFileInfo item[];
};

struct NNSSndArcInfo {
    /* 000 */ u8 blockHeader[8];  /* 'INFO' and size */
    /* 008 */ u32 seqOffset;  /* 0x08 -> NNSSndArcSeqInfo */
    /* 00c */ u32 seqArcOffset;  /* 0x0c -> NNSSndArcSeqArcInfo */
    /* 010 */ u32 bankOffset;  /* 0x10 -> NNSSndArcBankInfo */
    /* 014 */ u32 waveArcOffset;  /* 0x14 -> NNSSndArcWaveArcInfo */
    /* 018 */ u32 playerInfoOffset;  /* 0x18 -> NNSSndArcPlayerInfo */
    /* 01c */ u32 groupInfoOffset;  /* not used here */
    /* 020 */ u32 strmPlayerInfoOffset;  /* 0x20 -> NNSSndArcStrmPlayerInfo */
    /* 024 */ u32 strmOffset;  /* 0x24 -> NNSSndArcStrmInfo */
};

struct SNDWaveParam {
    /* 000 */ u8 format;  /* 0 PCM8, 1 PCM16, 2 ADPCM */
    /* 001 */ u8 loopFlag;  /* not used by the game */
    /* 002 */ u16 sampleRate;  /* Hz */
    /* 004 */ u16 timer;  /* not used by the game */
    /* 006 */ u16 loopStart;  /* words, not used by the game (it passes 1) */
    /* 008 */ u32 length;  /* words */
};

struct iSAL1_AudioManager_DS {
    /* 000 */ iSAL1_Item base;
    /* 030 */ iSAL0_List lists[AUDIO_LIST_COUNT];
    /* 080 */ void **dataSubHeaps;  /* "DataSubHeap_%02x" (seg19) */
    /* 084 */ void **sramSubHeaps;  /* "SRAMSubHeap_%02x" (seg19) */
    /* 088 */ u16 nextChannel;  /* start index of the round-robin search of AcquireChannel */
    /* 08a */ u8 pad_8a[2];
    /* 08c */ fx32 masterFrequency;  /* ratio */
    /* 090 */ u16 masterAttenuation;  /* 1/100 dB; from the effects volume option */
    /* 092 */ u8 isMuted;
    /* 093 */ u8 musicVolume;  /* percent, default 100 */
    /* 094 */ void *unk_94;  /* interface with vtable 02109980: slot 0 dtor, slot 8 called by Reset */
    /* 098 */ s32 unk_98[12];  /* cleared only */
    /* 0c8 */ u8 unk_c8;  /* 1 after Reset; while 1, UpdateChannels calls slot 78 first and stops if that fails */
    /* 0c9 */ u8 pad_c9[3];
    /* 0cc */ void *sramGlobalHeap;  /* (seg19) */
    /* 0d0 */ void *sramGameHeap;  /* (seg19) */
    /* 0d4 */ void *dataGlobalHeap;  /* (seg19) */
    /* 0d8 */ void *dataGameHeap;  /* (seg19) */
    /* 0dc */ s8 subHeapCount;  /* (seg19) */
    /* 0dd */ u8 pad_dd[3];
    /* 0e0 */ s32 heapState;  /* 0 none, 1 created, 2 game heaps opened (seg19) */
    /* 0e4 */ u8 unk_e4[0x20];
    /* 104 */ void *locks[5];  /* handle per list, tested by CreateLocks; no DS code sets it */
    /* 118 */ u8 unk_118[0xc];
    /* 124 */ s32 lockCount;  /* number of handles DestroyLocks visits; always 0 on DS */
    /* 128 */ u8 unk_128[0x40];  /* fields of the DS class start at 168 (seg21) */
    /* 168 */ u32 activeChannelMask;  /* hardware channel status, read once per update */
    /* 16c */ void *seqHeap;  /* NNSSndHeapHandle */
    /* 170 */ NNSSndArc soundArc;  /* 0xa0, "/Audio/ssr.sdat" */
    /* 210 */ NNSSndHandle seqHandle;  /* 4 bytes */
    /* 214 */ void *seqHeapMemory;  /* 0x20800 bytes */
    /* 218 */ u16 seqVolume;  /* 0..100; 0x7f at start */
    /* 21a */ u8 isSeqPaused;
    /* 21b */ u8 pad_21b;
    /* 21c */ u8 unk_21c[0x8004];  /* no access found */
    /* 8220 */ u8 unk_8220;  /* set to 0 by the constructor */
    /* 8221 */ u8 pad_8221[3];
};

struct Statics_020ebf84 {
    fx32 full, pi, two, degToRad;
};

struct UnkEntry_02059d0c {
    u8 pad0[0x50];
    char *f50;
    u8 pad54[3];
    u8 f57;
    u8 pad58;
    s8 f59;
};

struct UnkStruct_02059db4 {
    u8 pad0[0x30];
    fx32 f30;
    void *f34;
    s32 f38;
    u8 pad3c[0xc];
    void *f48;
    u8 pad4c[4];
    char *f50;
    u8 pad54[4];
    u8 f58;
    u8 pad59;
    u8 f5a;
};

struct UnkEntry_02059f38 {
    u8 pad0[0x30];
    u32 f30;
    s32 f34;
    s32 f38;
    u8 pad3c[0xc];
    ChannelData_Exp_NDS *f48;
    u8 pad4c[4];
    char *f50;
    u16 f54;
    u8 f56;
    u8 pad57;
    u8 f58;
    u8 pad59;
    u8 f5a;
};

struct UnkSub_02059fd8 {
    u8 type;
    u8 pad1;
    u16 f2;
};

struct UnkSrc_02059fd8 {
    u8 pad0[0x18];
    UnkSub_02059fd8 sub; /* 0x18 */
    u8 pad1c[8];
    u8 f24[1];           /* 0x24 */
};

struct UnkDst_02059fd8 {
    u8 pad0[0x30];
    s32 f30;
    void *f34;
    s32 f38;
    u8 pad3c[0x1c];
    u8 f58;
    u8 pad59;
    u8 f5a;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Statics_020ebf84 sAngleConstants_iSAL1_AudioManager_DS;
extern u8 ChannelData_Exp_NDS_vtable[];
extern u8 data_0210996c[];
extern u8 data_02109980[];
extern u8 data_0210998c[];
extern u8 iSAL1_AudioManager_DS_vtable[];
extern char data_02109a8c[];
extern char data_02109a9c[];
extern char data_02109ab8[];
extern char data_02109adc[];
extern char data_02109ae0[];
extern char data_02109ae4[];
extern char data_02109aec[];
extern char data_02109b0c[];
extern char data_02109b44[];
extern char data_02109b84[];
extern char data_02109ba4[];
extern char data_02109bd0[];
extern char data_02109bfc[];
extern char data_02109c28[];
extern char data_02109c30[];
extern char data_02109c34[];
extern char data_02109c38[];
extern char data_02109c3c[];
extern char data_02109c40[];
extern char data_02109c44[];
extern char data_02109c48[];
extern char data_02109c4c[];
extern char data_02109c50[];
extern char data_02109c54[];
extern char data_02109c58[];
extern char data_02109c5c[];
extern char data_02109c60[];
extern u8 sSeqHeapCreated;

iSAL1_AudioManager_DS *iSAL1_AudioManager_DS_ctor(iSAL1_AudioManager_DS *o, s32 itemName, const char *name);
UnkObj_02059a40 *iSAL1_AudioManager_DS_dtor(UnkObj_02059a40 *o);
UnkObj_02059a60 *iSAL1_AudioManager_DS_deletingDtor(UnkObj_02059a60 *o);
s32 iSAL1_AudioManager_DS_Init(UnkObj_02059a84 *o);
s32 iSAL1_AudioManager_DS_AllocSeqHeap(s32 p0);
s32 iSAL1_AudioManager_DS_PlaySeq(iSAL1_AudioManager_DS *o, void *a);
s32 iSAL1_AudioManager_DS_StopSeq(s32 p0);
void iSAL1_AudioManager_DS_SetSeqVolume(UnkObj59_w17 *o, u16 vol);
s32 iSAL1_AudioManager_DS_IsSeqPaused(s32 p0);
void iSAL1_AudioManager_DS_SetMusicVolume(u8 *p0, s32 p1);
void iSAL1_AudioManager_DS_PauseSeq(UnkObj59_w17 *o, BOOL on);
void iSAL1_AudioManager_DS_Reset(s32 p0);
BOOL iSAL1_AudioManager_DS_unk_02059cac(UnkOwner_02059cac_iSAL1_AudioManager_DS_unk_02059cac *o);
void func_02059d00(void);
void func_02059d04(void);
s32 iSAL1_AudioManager_DS_unk_02059d08(void);
s32 iSAL1_AudioManager_DS_LoadChannelDataFileImpl(void *o, UnkEntry_02059d0c *e, const char *name);
s32 iSAL1_AudioManager_DS_LoadDsw(void *unused, UnkStruct_02059db4 *o);
s32 iSAL1_AudioManager_DS_SetupDss(void *o, UnkEntry_02059f38 *e);
s32 iSAL1_AudioManager_DS_SetupDswFromMemory(void *o, UnkDst_02059fd8 *d, UnkSrc_02059fd8 *s, s32 n);
s32 iSAL1_AudioManager_DS_Update(s32 p0, s32 p1);
s32 iSAL1_AudioManager_DS_GetActiveChannelMask(s32 p0);
s32 iSAL1_AudioManager_DS_DebugPrintVoices(UnkObj_w17 *o);
s32 iSAL1_AudioManager_DS_unk_0205a1ec(void);
s32 iSAL1_AudioManager_DS_unk_0205a1f0(void);
s32 iSAL1_AudioManager_DS_unk_0205a1f4(void);
s32 iSAL1_AudioManager_DS_unk_0205a1f8(void);
s32 iSAL1_AudioManager_DS_unk_0205a1fc(void);
s32 iSAL1_AudioManager_DS_unk_0205a200(void);
s32 ChannelData_Exp_NDS_deletingDtor(s32 p0);
void ChannelData_Exp_NDS_dtor(void);
s32 func_0205a214(s32 p0);
void func_0205a220(void);
s32 func_0205a224(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_ISAL1_AUDIOMANAGER_DS_H */
