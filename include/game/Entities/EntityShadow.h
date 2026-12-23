#ifndef GAME_ENTITIES_ENTITYSHADOW_H
#define GAME_ENTITIES_ENTITYSHADOW_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "engine/Resource/ParamFile.h"
#include "game/types.h"

typedef struct EntityProperty EntityProperty;
typedef struct EntityRecord EntityRecord;
typedef struct EntityShadow EntityShadow;
typedef union MtxFx33 MtxFx33;
typedef struct NameHash NameHash;
typedef struct ShadowResources ShadowResources;
typedef struct UnkStruct_0203c468 UnkStruct_0203c468;
typedef struct VecFx32 VecFx32;

typedef enum EntityPropertyType {
    ENTITY_PROPERTY_INT = 0,
    ENTITY_PROPERTY_FIXED = 1,
    ENTITY_PROPERTY_VECTOR = 2,
    ENTITY_PROPERTY_COLOUR = 3,
    ENTITY_PROPERTY_ENUM = 4,
    ENTITY_PROPERTY_BOOL = 5,
    ENTITY_PROPERTY_STRING = 6
} EntityPropertyType;

struct EntityProperty {
    /* 000 */ NameHash key;
    /* 004 */ s32 type;  /* EntityPropertyType */
};

struct EntityRecord {
    /* 000 */ NameHash type;
    /* 004 */ s32 id;  /* 1 = take nextId */
    /* 008 */ s32 group;
    /* 00c */ VecFx32 position;
    /* 018 */ s32 rotX;  /* degrees */
    /* 01c */ s32 rotY;
    /* 020 */ s32 rotZ;
    /* 024 */ s32 propertyCount;
};

struct EntityShadow {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ u8 unk_4;
    /* 005 */ u8 pad_5[0xb];
    /* 010 */ VecFx32 position;
    /* 01c */ VecFx32 scale;
    /* 028 */ MtxFx33 rotation;
    /* 04c */ u16 colour;  /* 800 = dark blue */
    /* 04e */ u8 pad_4e[0x2];
    /* 050 */ s32 alpha;  /* 1c, 0..1f */
};

struct UnkStruct_0203c468 {
    void *vt;
    u8 f4;
    u8 pad5[3];
    s32 f8;
    s16 fc;
    u8 fe;
    u8 ff;
    u8 pad10[0x18];
    u8 f28[0x24];
    u16 f4c;
    u8 pad4e[2];
    s32 f50;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 EntityShadow_vtable[];
extern char data_02107efc[];
extern char data_02107f04[];
extern ShadowResources sShadowResources;
extern u8 sShadowDisplayListInfo[];

UnkStruct_0203c468 *EntityShadow_ctor(UnkStruct_0203c468 *p);
s32 EntityShadow_dtor(u8 *p0);
s32 EntityShadow_deletingDtor(u8 *p0);
void EntityShadow_LoadResources(void);
void EntityShadow_FreeResources(void);
void EntityShadow_Draw(EntityShadow *p);
s32 EntityShadow_GetBounds(u8 *p0, u8 *p1, u8 *p2, u8 *p3);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ENTITIES_ENTITYSHADOW_H */
