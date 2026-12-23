#ifndef GAME_ENTITIES_TRIGGERLOCATOR_H
#define GAME_ENTITIES_TRIGGERLOCATOR_H

#include <nitro/types.h>
#include "base.h"
#include "game/Entities/Entity.h"

typedef struct Entity Entity;
typedef struct Hash_020363ac Hash_020363ac;
typedef struct TriggerLocator TriggerLocator;

typedef enum TriggerEffect {
    TRIGGER_STICKY_TRACK = 0,
    TRIGGER_GREEN_ZONE = 1,
    TRIGGER_YELLOW_ZONE = 2,
    TRIGGER_RED_ZONE = 3,
    TRIGGER_RANDOM_ZONE = 4,
    TRIGGER_ORDERED_ZONE = 5,
    TRIGGER_NO_ZONE = 6,
    TRIGGER_P1_START = 7,
    TRIGGER_P2_START = 8,
    TRIGGER_P3_START = 9,
    TRIGGER_P4_START = 10
} TriggerEffect;

struct TriggerLocator {
    /* 000 */ Entity base;
    /* 050 */ s32 effect;  /* TriggerEffect */
};

struct Hash_020363ac { u32 v; };

#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_021077f0[];
extern u8 sTriggerLocatorTypeHashGuard[];
extern Hash_020363ac kTriggerHashP4Start;
extern Hash_020363ac kTriggerHashP3Start;
extern Hash_020363ac kTriggerHashP2Start;
extern Hash_020363ac kTriggerHashP1Start;
extern Hash_020363ac kTriggerHashNoZone;
extern Hash_020363ac kTriggerHashRandomZone;
extern Hash_020363ac kTriggerHashOrderedZone;
extern Hash_020363ac kTriggerHashRedZone;
extern Hash_020363ac kTriggerHashYellowZone;
extern Hash_020363ac kTriggerHashGreenZone;
extern Hash_020363ac kTriggerHashStickyTrack;
extern Hash_020363ac kTriggerHashEffect;
extern u32 sTriggerLocatorTypeHash;

s32 TriggerLocator_Init(u8 *p0);
void TriggerLocator_SetEnumProperty(TriggerLocator *p, Hash_020363ac a, Hash_020363ac b);
int TriggerLocator_PostInit(TriggerLocator *o);
void TriggerLocator_Update(void);
void TriggerLocator_GetTypeHash(u8 *p0);
s32 TriggerLocator_dtor(s32 p0);
s32 TriggerLocator_deletingDtor(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ENTITIES_TRIGGERLOCATOR_H */
