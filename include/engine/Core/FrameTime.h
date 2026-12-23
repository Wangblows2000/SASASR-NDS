#ifndef ENGINE_CORE_FRAMETIME_H
#define ENGINE_CORE_FRAMETIME_H

#include <nitro/types.h>
#include "base.h"

typedef struct FrameTime FrameTime;

struct FrameTime {
    /* 000 */ u32 ms;
    /* 004 */ u32 us;
    /* 008 */ u64 lastTick;
};

#ifdef __cplusplus
extern "C" {
#endif

extern FrameTime gFrameTime;

void FrameTime_Update(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_CORE_FRAMETIME_H */
