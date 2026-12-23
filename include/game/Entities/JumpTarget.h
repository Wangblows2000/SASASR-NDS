#ifndef GAME_ENTITIES_JUMPTARGET_H
#define GAME_ENTITIES_JUMPTARGET_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "game/Entities/Entity.h"

typedef struct Entity Entity;
typedef struct JumpTarget JumpTarget;
typedef struct NameHash NameHash;
typedef struct UnkObj_02017b7c UnkObj_02017b7c;

struct JumpTarget {
    /* 000 */ Entity base;
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_02104398[];
extern u32 sJumpTargetTypeHashGuard;
extern NameHash sJumpTargetTypeHash;

BOOL JumpTarget_Init(UnkObj_02017b7c *o);
void JumpTarget_Update(void);
void JumpTarget_GetTypeHash(NameHash *out);
s32 JumpTarget_dtor(s32 p0);
s32 JumpTarget_deletingDtor(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ENTITIES_JUMPTARGET_H */
