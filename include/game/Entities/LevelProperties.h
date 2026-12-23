#ifndef GAME_ENTITIES_LEVELPROPERTIES_H
#define GAME_ENTITIES_LEVELPROPERTIES_H

#include <nitro/types.h>
#include "base.h"
#include "game/Entities/Entity.h"
#include "game/Entities/Lights.h"

typedef struct Entity Entity;
typedef struct LevelProperties LevelProperties;
typedef struct NameHash NameHash;
typedef struct UnkHash UnkHash;
typedef struct UnkHash_02017c6c UnkHash_02017c6c;

struct LevelProperties {
    /* 000 */ Entity base;
    /* 050 */ u16 fogColour;
    /* 052 */ u8 pad_52[0x2];
    /* 054 */ s32 fogOffset;  /* default 0x7d00 */
    /* 058 */ s32 fogSlope;  /* default 4 */
    /* 05c */ u8 fogEnabled;
    /* 05d */ u8 pad_5d[0x1];
    /* 05e */ u16 backgroundColour;
};

struct UnkHash_02017c6c { u32 v; };

#ifdef __cplusplus
extern "C" {
#endif

extern char data_021043e8[];
extern u32 sLevelPropertiesTypeHashGuard;
extern UnkHash_02017c6c kLevelPropBackgroundColour;
extern UnkHash_02017c6c kLevelPropFogEnabled;
extern UnkHash_02017c6c kLevelPropFogSlope;
extern UnkHash_02017c6c kLevelPropFogOffset;
extern UnkHash_02017c6c kLevelPropFogColour;
extern u32 sLevelPropertiesTypeHash;

s32 LevelProperties_Init(LevelProperties *p);
void LevelProperties_SetColourProperty(LevelProperties *p, UnkHash h, u16 v);
void LevelProperties_SetIntProperty(LevelProperties *p, UnkHash h, u32 v);
void LevelProperties_SetBoolProperty(LevelProperties *o, UnkHash_02017c6c h, u8 v);
s32 LevelProperties_PostInit(u8 *p0);
void LevelProperties_Update(void);
void LevelProperties_GetTypeHash(NameHash *out);
s32 LevelProperties_dtor(s32 p0);
s32 LevelProperties_deletingDtor(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ENTITIES_LEVELPROPERTIES_H */
