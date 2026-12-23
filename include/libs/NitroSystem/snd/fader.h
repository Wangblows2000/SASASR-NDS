#ifndef LIBS_NITROSYSTEM_SND_FADER_H
#define LIBS_NITROSYSTEM_SND_FADER_H

#include <nitro/types.h>
#include "base.h"

typedef struct NNSSndFader NNSSndFader;

struct NNSSndFader {
    /* 000 */ s32 origin;  /* value at the last Set */
    /* 004 */ s32 target;  /* volume in 8.8 fixed point, 0x7f00 is full */
    /* 008 */ s32 counter;  /* 0x08 frames passed */
    /* 00c */ s32 frame;  /* length in frames */
};

#ifdef __cplusplus
extern "C" {
#endif

void NNSi_SndFaderInit(u8 *p0);
void NNSi_SndFaderSet(u8 *p0, s32 p1, s32 p2);
s32 NNSi_SndFaderGet(u8 *p0);
void NNSi_SndFaderUpdate(NNSSndFader *o);
BOOL NNSi_SndFaderIsFinished(NNSSndFader *o);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_SND_FADER_H */
