#ifndef LIBS_NITROSDK_SND_SND_WORK_H
#define LIBS_NITROSDK_SND_SND_WORK_H

#include <nitro/types.h>
#include "base.h"

typedef struct W187SndShared W187SndShared;
typedef struct W187SndTrk W187SndTrk;

#define SND_WAIT_QUEUE_NUM         8     /* lists sent but not finished; the ring has one slot more */

struct W187SndTrk {
    s16 note[16];
    u32 x20;
};

struct W187SndShared {
    volatile u32 x0;
    volatile u32 x4;
    volatile u16 x8;
    volatile u16 xa;
    u8 pad[0x14];
    W187SndTrk trk[16];
    s16 x260[16];
};

#ifdef __cplusplus
extern "C" {
#endif

s32 SND_GetPlayerStatus(void);
s32 SND_GetChannelStatus(void);
s32 SNDi_GetFinishedCommandTag(void);
void SNDi_InitSharedWork(W187SndShared *p);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_SND_SND_WORK_H */
