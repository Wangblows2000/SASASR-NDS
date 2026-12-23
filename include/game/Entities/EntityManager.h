#ifndef GAME_ENTITIES_ENTITYMANAGER_H
#define GAME_ENTITIES_ENTITYMANAGER_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"

typedef struct Entity Entity;
typedef struct EntityManager EntityManager;
typedef struct EntityType EntityType;
typedef struct Factory_0200f174_EntityManager_CreateEntity Factory_0200f174_EntityManager_CreateEntity;
typedef struct Hash_0200f174 Hash_0200f174;
typedef struct Id_0200f174 Id_0200f174;
typedef struct Item_0200f174 Item_0200f174;
typedef struct NameHash NameHash;
typedef struct Obj_0200f2e4 Obj_0200f2e4;
typedef struct UnkEntry_0200f130 UnkEntry_0200f130;
typedef struct UnkStruct_0200f130 UnkStruct_0200f130;
typedef struct UnkStruct_0200f6dc_Obj UnkStruct_0200f6dc_Obj;
typedef struct UnkStruct_0200f718_EntityManager_FindFirstByType UnkStruct_0200f718_EntityManager_FindFirstByType;
typedef struct UnkStruct_0200f718_Obj UnkStruct_0200f718_Obj;
typedef struct UnkStruct_0200f778_EntityManager_FindNextByType UnkStruct_0200f778_EntityManager_FindNextByType;
typedef struct UnkStruct_0200f778_Obj UnkStruct_0200f778_Obj;
typedef struct UnkStruct_Handle4 UnkStruct_Handle4;

struct EntityType {
    /* 000 */ NameHash name;
    /* 004 */ Entity *(*create)(void);
    /* 008 */ u8 isAlwaysLoaded;  /* ignores the group of the record */
};

struct EntityManager {
    /* 000 */ u32 nextId;  /* starts at the hash of "namegen0000" */
    /* 004 */ EntityType types[48];
    /* 244 */ s32 typeCount;
    /* 248 */ Entity *objects[256];
    /* 648 */ s32 count;
    /* 64c */ u8 isPaused;
};

struct UnkStruct_Handle4 {
    u32 v;
};

struct Id_0200f174 { s32 v; };

struct UnkEntry_0200f130 {
    s32 id;
    u32 f4;
    u32 f8;
};

struct UnkStruct_0200f130 {
    NameHash name;
    UnkEntry_0200f130 entries[48];
    u32 f244;
    u8 pad248[0x400];
    u32 f648;
    u8 f64c;
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_02103f44[];

UnkStruct_0200f130 *EntityManager_ctor(UnkStruct_0200f130 *p);
Item_0200f174 *EntityManager_CreateEntity(Factory_0200f174_EntityManager_CreateEntity *o, Hash_0200f174 key, Id_0200f174 id, void *arg);
void EntityManager_DestroyEntity(EntityManager *s, UnkStruct_Handle4 key);
void EntityManager_DestroyAll(EntityManager *s);
void EntityManager_LoadEntities(EntityManager *self, UnkStruct_Handle4 h1, UnkStruct_Handle4 h2, void (*cb)(Obj_0200f2e4 *), s32 group);
void EntityManager_Update(EntityManager *s);
UnkStruct_0200f6dc_Obj *EntityManager_FindById(EntityManager *s, UnkStruct_Handle4 key);
UnkStruct_0200f718_Obj *EntityManager_FindFirstByType(UnkStruct_0200f718_EntityManager_FindFirstByType *s, UnkStruct_Handle4 type);
UnkStruct_0200f778_Obj *EntityManager_FindNextByType(UnkStruct_0200f778_EntityManager_FindNextByType *s, UnkStruct_0200f778_Obj *cur);
void EntityManager_RegisterType(EntityManager *s, NameHash key, u32 b, u8 c);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ENTITIES_ENTITYMANAGER_H */
