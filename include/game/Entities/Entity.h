#ifndef GAME_ENTITIES_ENTITY_H
#define GAME_ENTITIES_ENTITY_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Entity Entity;
typedef struct Entity_vtbl Entity_vtbl;
typedef struct Model Model;
typedef union MtxFx33 MtxFx33;
typedef struct NameHash NameHash;
typedef struct UnkObj_0200efb4 UnkObj_0200efb4;
typedef struct UnkStruct_0200ef70 UnkStruct_0200ef70;
typedef struct UnkStruct_0200efb4 UnkStruct_0200efb4;
typedef struct VecFx32 VecFx32;

struct Entity {
    /* 000 */ const struct Entity_vtbl *vtable;
    /* 004 */ VecFx32 position;  /* zeroed by Entity Init */
    /* 010 */ MtxFx33 rotation;  /* identity by Entity Init */
    /* 034 */ VecFx32 scale;  /* 1.0 by Entity Init */
    /* 040 */ Model *model;
    /* 044 */ NameHash id;  /* compared in EntityManager_FindById */
    /* 048 */ u8 unk_48;  /* set to 1 by Entity Init */
    /* 049 */ u8 isActive;  /* EntityManager_Update skips the entity when 0 */
    /* 04a */ u8 pad_4a[0x2];
    /* 04c */ void *unk_4c;  /* object deleted by the Entity destructor */
};

struct Entity_vtbl {
    void (*dtor)(Entity *self);
    void (*deletingDtor)(Entity *self);
    void (*Update)(Entity *self);
    BOOL (*Init)(Entity *self, void *params);
    NameHash (*GetTypeHash)(Entity *self);
    void (*Draw)(Entity *self);
    void (*SetIntProperty)(Entity *self, NameHash key, s32 value);
    void (*unk_1c)(Entity *self);
    void (*SetFixedProperty)(Entity *self, NameHash key, fx32 value);
    void (*SetVectorProperty)(Entity *self, NameHash key, const VecFx32 *value);
    void (*SetColourProperty)(Entity *self, NameHash key, u16 value);
    void (*SetEnumProperty)(Entity *self, NameHash key, NameHash value);
    void (*SetBoolProperty)(Entity *self, NameHash key, BOOL value);
    void (*SetStringProperty)(Entity *self, NameHash key, const char *value);
    void (*SetVisible)(Entity *self, BOOL visible);
};

struct UnkObj_0200efb4 {
    u8 pad0[0x20];
    void *f20;
    void *f24;
    void *f28;
};

struct UnkStruct_0200efb4 {
    void *vt;
    u8 f4[0xc];
    u8 f10[0x24];
    u8 f34[0xc];
    UnkObj_0200efb4 *f40;
};

struct UnkStruct_0200ef70 {
    u8 pad[0x40];
    Model *a;
    u8 pad44[5];
    u8 b49;
    u8 pad4a[2];
    Model *c;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 Entity_vtable[];
extern char data_02103f30[];
extern char data_02103f3c[];

void Entity_ctor(Entity *p);
s32 Entity_dtor(u8 *p0);
s32 Entity_deletingDtor(u8 *p0);
s32 Entity_dtorBase(u8 *p0);
BOOL Entity_Init(Entity *o);
void Entity_BindModelTransform(u8 *p0);
void Entity_SetVisible(UnkStruct_0200ef70 *p, u8 v);
void Entity_CreateShadow(u8 *p0);
void Entity_LoadModel(UnkStruct_0200efb4 *p, NameHash h, s32 b, s32 c);
void Entity_CreateModel(void *self, NameHash h, const char *name, u32 *out, u8 flag);
void Entity_SetTrackSection(u8 *p0, s32 p1);
s32 Entity_GetTrackSection(u8 *p0);
s32 Entity_PostInit(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ENTITIES_ENTITY_H */
