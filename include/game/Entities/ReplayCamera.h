#ifndef GAME_ENTITIES_REPLAYCAMERA_H
#define GAME_ENTITIES_REPLAYCAMERA_H

#include <nitro/types.h>
#include "base.h"
#include "game/Entities/Entity.h"

typedef struct Entity Entity;
typedef struct Hash_02032200 Hash_02032200;
typedef struct ReplayCamera ReplayCamera;

struct ReplayCamera {
    /* 000 */ Entity base;
    /* 050 */ u8 isTourPoint;  /* property "IntroCam" */
};

struct Hash_02032200 { u32 v; };

#ifdef __cplusplus
extern "C" {
#endif

extern u32 kIntroCamHash;
extern u8 data_02106d84[];
extern u8 ReplayCamera_vtable[];
extern u8 sReplayCameraTypeHashGuard[];
extern u8 sReplayCameraTypeHash[];

s32 ReplayCamera_Init(s32 p0, s32 p1);
void ReplayCamera_SetBoolProperty(ReplayCamera *p, Hash_02032200 h, u8 v);
s32 ReplayCamera_PostInit(s32 p0);
void ReplayCamera_Update(void);
void ReplayCamera_GetTypeHash(u8 *p0);
s32 ReplayCamera_dtor(s32 p0);
s32 ReplayCamera_deletingDtor(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ENTITIES_REPLAYCAMERA_H */
