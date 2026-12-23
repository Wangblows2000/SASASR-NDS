#ifndef GAME_RACE_RACERCOUNTERS_H
#define GAME_RACE_RACERCOUNTERS_H

#include <nitro/types.h>
#include "base.h"

typedef struct Racer Racer;
typedef struct RacerCounters RacerCounters;
typedef struct UnkStruct_020208e0 UnkStruct_020208e0;
typedef struct UnkStruct_02020900 UnkStruct_02020900;

typedef enum RacerCounterId {
    RACER_COUNTER_DISTANCE = 0,
    RACER_COUNTER_DRIFT_DISTANCE = 1,
    RACER_COUNTER_UNK_2 = 2,
    RACER_COUNTER_HITS_DEALT = 3,
    RACER_COUNTER_HITS_TAKEN = 4,
    RACER_COUNTER_RESPAWNS = 5,
    RACER_COUNTER_SCORE = 6,
    RACER_COUNTER_UNK_7 = 7,
    RACER_COUNTER_COLLECTED = 8,
    RACER_COUNTER_UNK_9 = 9,
    RACER_COUNTER_STARS = 10,
    RACER_COUNTER_ALL_STARS = 11,
    RACER_COUNTER_COUNT = 12
} RacerCounterId;

struct RacerCounters {
    /* 000 */ Racer *racer;
    /* 004 */ s32 values[RACER_COUNTER_COUNT];
};

struct UnkStruct_02020900 {
    u8 *f0;
    s32 vals[1];
};

#ifdef __cplusplus
extern "C" {
#endif

void RacerCounters_Init(RacerCounters *p, s32 v);
void RacerCounters_Set(UnkStruct_020208e0 *p, s32 idx, u32 val, BOOL force);
void RacerCounters_Add(UnkStruct_02020900 *p, s32 idx, s32 delta);

#ifdef __cplusplus
}
#endif

#endif /* GAME_RACE_RACERCOUNTERS_H */
