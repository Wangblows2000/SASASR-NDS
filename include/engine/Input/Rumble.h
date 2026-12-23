#ifndef ENGINE_INPUT_RUMBLE_H
#define ENGINE_INPUT_RUMBLE_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkStruct_02114f20_02037304 UnkStruct_02114f20_02037304;

struct UnkStruct_02114f20_02037304 {
    s32 pad0[2];
    s32 a[6];
    s32 b[6];
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkStruct_02114f20_02037304 sRumblePulse;

s32 Rumble_IsPakPresent(void);
void Rumble_Start(s32 n, s32 v, s32 a2, s32 a3);
void Rumble_PlayBoost(void);
void Rumble_PlayHeavyHit(void);
void Rumble_PlayLightHit(void);
void Rumble_PlayDriftStart(void);
void Rumble_Stop(void);
void Rumble_SetPaused(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_INPUT_RUMBLE_H */
