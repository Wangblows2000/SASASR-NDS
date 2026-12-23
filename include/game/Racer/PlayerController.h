#ifndef GAME_RACER_PLAYERCONTROLLER_H
#define GAME_RACER_PLAYERCONTROLLER_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct GateTuning GateTuning;
typedef union MtxFx33 MtxFx33;
typedef struct NameHash NameHash;
typedef struct PlayerController PlayerController;
typedef struct Racer Racer;
typedef struct UnkStruct_0201ad64 UnkStruct_0201ad64;
typedef struct VecFx32 VecFx32;

struct GateTuning {
    /* 000 */ fx32 height;  /* 2.0 */
    /* 004 */ fx32 groundProbe;  /* 10.0 */
    /* 008 */ NameHash timeM10;
    /* 00c */ NameHash timeM5;
    /* 010 */ NameHash timeP15;
    /* 014 */ NameHash timeP10;
    /* 018 */ NameHash timeP5;
    /* 01c */ NameHash timeP2;
    /* 020 */ NameHash timeBonus;
    /* 024 */ NameHash red;
    /* 028 */ NameHash yellow;
    /* 02c */ NameHash green;
    /* 030 */ NameHash large;
    /* 034 */ NameHash normal;
    /* 038 */ NameHash small;
    /* 03c */ NameHash size;
    /* 040 */ NameHash colour;
    /* 044 */ NameHash clampToGround;
};

struct PlayerController {
    /* 000 */ void *vtable;
    /* 004 */ Racer *racer;  /* 04 */
    /* 008 */ VecFx32 prevPos;
    /* 014 */ VecFx32 prevVelocity;
    /* 020 */ MtxFx33 prevRotation;
};

#ifdef __cplusplus
extern "C" {
#endif

extern s32 data_021049bc;
extern u8 PlayerController_vtable[];

GateTuning *PlayerController_ctor(GateTuning *o, u32 a);
void PlayerController_Update(UnkStruct_0201ad64 *self, s32 p1);
void PlayerController_dtor(void);
s32 PlayerController_deletingDtor(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_RACER_PLAYERCONTROLLER_H */
