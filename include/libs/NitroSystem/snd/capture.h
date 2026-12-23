#ifndef LIBS_NITROSYSTEM_SND_CAPTURE_H
#define LIBS_NITROSYSTEM_SND_CAPTURE_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSystem/snd/fader.h"

typedef struct NNSSndFader NNSSndFader;
typedef struct NNSiSndCaptureParam NNSiSndCaptureParam;

typedef enum NNSiSndCaptureType {
    NNSi_SND_CAPTURE_TYPE_REVERB = 0,
    NNSi_SND_CAPTURE_TYPE_EFFECT = 1
} NNSiSndCaptureType;

struct NNSiSndCaptureParam {
    /* 000 */ BOOL activeFlag;  /* never set: the start functions are not linked */
    /* 004 */ NNSiSndCaptureType type;
    /* 008 */ u32 unk_8;  /* format in pokediamond, no access here */
    /* 00c */ void *buffer_L;
    /* 010 */ void *buffer_R;
    /* 014 */ u32 bufSize;  /* 0x14 bytes per side */
    /* 018 */ u32 blockSize;  /* by pokediamond, no access here */
    /* 01c */ u32 curBlock;  /* reset after sleep */
    /* 020 */ u32 lockedChannelMask;  /* given to NNS_SndUnlockChannel */
    /* 024 */ u32 channelMask;
    /* 028 */ u32 captureMask;
    /* 02c */ s32 alarmNo;  /* negative if none */
    /* 030 */ u32 interval;  /* by pokediamond, no access here */
    /* 034 */ void *callback;  /* by pokediamond, no access here */
    /* 038 */ void *arg;  /* by pokediamond, no access here */
    /* 03c */ NNSSndFader fader;
    /* 04c */ BOOL stopOnFadeEnd;
    /* 050 */ s32 volume;  /* last volume sent, 0..127 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sIsThreadCreated[];
extern u8 sMesgQ[];
extern NNSiSndCaptureParam sCapParam;

void NNSi_SndCaptureInit(void);
void NNSi_SndCaptureMain(void);
void NNSi_SndCaptureStop(void);
void NNSi_SndCaptureBeginSleep(void);
void NNSi_SndCaptureEndSleep(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_SND_CAPTURE_H */
