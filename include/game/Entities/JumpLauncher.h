#ifndef GAME_ENTITIES_JUMPLAUNCHER_H
#define GAME_ENTITIES_JUMPLAUNCHER_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "game/Entities/Entity.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Entity Entity;
typedef struct JumpLauncher JumpLauncher;
typedef struct NameHash NameHash;
typedef struct Obj_020179d8 Obj_020179d8;
typedef struct VecFx32 VecFx32;

struct JumpLauncher {
    /* 000 */ Entity base;
    /* 050 */ NameHash targetName;
    /* 054 */ Entity *target;  /* a JumpTarget */
    /* 058 */ s32 pathNode;
    /* 05c */ s32 segment;
    /* 060 */ VecFx32 direction;
    /* 06c */ VecFx32 up;
    /* 078 */ VecFx32 rangePos;  /* pos - 10 * up; racers above it are in range */
};

#ifdef __cplusplus
extern "C" {
#endif

extern fx32 kJumpLauncherTuning[2];
extern char data_02104344[];
extern u32 sJumpLauncherTypeHashGuard;
extern NameHash sJumpLauncherTypeHash;

s32 JumpLauncher_Init(u8 *p0);
BOOL JumpLauncher_PostInit(JumpLauncher *o);
void JumpLauncher_SetStringProperty(u8 *p0, s32 p1, s32 p2);
void JumpLauncher_Draw(void);
void JumpLauncher_Update(Obj_020179d8 *o);
void JumpLauncher_GetTypeHash(NameHash *out);
s32 JumpLauncher_dtor(s32 p0);
s32 JumpLauncher_deletingDtor(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ENTITIES_JUMPLAUNCHER_H */
