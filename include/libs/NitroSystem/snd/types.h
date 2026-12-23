#ifndef LIBS_NITROSYSTEM_SND_TYPES_H
#define LIBS_NITROSYSTEM_SND_TYPES_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/spi/pm.h"
#include "libs/NitroSystem/fnd/list.h"

typedef struct NNSFndLink NNSFndLink;
typedef struct NNSSndStrm NNSSndStrm;
typedef struct PMSleepCallbackInfo PMSleepCallbackInfo;

typedef enum NNSSndStrmCallbackStatus {
    NNS_SND_STRM_CALLBACK_SETUP = 0,
    NNS_SND_STRM_CALLBACK_INTERVAL = 1
} NNSSndStrmCallbackStatus;

typedef enum NNSSndStrmFormat {
    NNS_SND_STRM_FORMAT_PCM8 = 0,
    NNS_SND_STRM_FORMAT_PCM16 = 1
} NNSSndStrmFormat;

typedef void (*NNSSndStrmCallback)(NNSSndStrmCallbackStatus status, int numChannels, void *buffer[],
                                   u32 len, NNSSndStrmFormat format, void *arg);

struct NNSSndStrm {
    /* 000 */ NNSFndLink link;  /* link in sStrmList */
    /* 008 */ PMSleepCallbackInfo preSleepInfo;  /* BeginSleep_stream */
    /* 018 */ PMSleepCallbackInfo postSleepInfo;  /* EndSleep_stream */
    /* 028 */ NNSSndStrmFormat format;
    /* 02c */ s32 activeFlag : 1;  /* bit 0, set by NNS_SndStrmSetup */
    /* 02c */ s32 startFlag : 1;  /* bit 1, set by NNS_SndStrmStart */
    /* 030 */ u32 bufSize;  /* 0x30 bytes per channel */
    /* 034 */ s32 interval;  /* number of blocks; 1 during the first fill */
    /* 038 */ NNSSndStrmCallback callback;
    /* 03c */ void *arg;
    /* 040 */ s32 curBlock;
    /* 044 */ s32 volume;  /* in 0.1 dB */
    /* 048 */ s32 alarmNo;
    /* 04c */ u32 channelMask;  /* locked channels, 0 if none */
    /* 050 */ s32 numChannels;
    /* 054 */ u8 channelNo[16];  /* hardware channels */
};

#endif /* LIBS_NITROSYSTEM_SND_TYPES_H */
