#ifndef ENGINE_GRAPHICS_UI_UIOBJECTREGISTRY_H
#define ENGINE_GRAPHICS_UI_UIOBJECTREGISTRY_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Resource/ParamFile.h"

typedef struct UiMapNode UiMapNode;
typedef struct UiObjectRegistry UiObjectRegistry;
typedef struct UnkInfo_02063c34 UnkInfo_02063c34;
typedef struct UnkInfo_02063c60 UnkInfo_02063c60;
typedef struct UnkInfo_0206410c UnkInfo_0206410c;
typedef struct UnkStruct_02063c34 UnkStruct_02063c34;
typedef struct UnkStruct_02063c60 UnkStruct_02063c60;
typedef struct UnkStruct_0206410c UnkStruct_0206410c;
typedef struct W20MapVOwner_UiObjectRegistry_Find W20MapVOwner_UiObjectRegistry_Find;

typedef enum UiObjectFlags {
    UI_OBJECT_VISIBLE = 1,
    UI_OBJECT_IN_DRAW_LIST = 2,
    UI_OBJECT_IN_UPDATE_LIST = 4,
    UI_OBJECT_ANIM_PLAYING = 8,
    UI_OBJECT_DIRTY = 16,
    UI_OBJECT_DISABLED = 32
} UiObjectFlags;

typedef enum UiObjectType {
    UIOBJECT_TEXTURE = 1381259348,
    UIOBJECT_POINTER = 1381256784
} UiObjectType;

struct UiMapNode {
    /* 000 */ s32 height;
    /* 004 */ UiMapNode *left;
    /* 008 */ UiMapNode *right;
    /* 00c */ UiMapNode *parent;
    /* 010 */ StringKey key;  /* set after construction */
};

struct UiObjectRegistry {
    /* 000 */ UiMapNode *root;  /* node = object + 4 */
    /* 004 */ u8 *createPtr;  /* next free byte in the object memory of the scene being created */
};

typedef u32 UnkKey_02063e34;

struct UnkInfo_0206410c {
    u32 f0;
    u32 type;
};

struct UnkStruct_0206410c {
    u8 pad0[0xd0];
    UnkInfo_0206410c *fd0;
};

struct UnkInfo_02063c34 {
    u32 f0;
    u32 type;
};

struct UnkStruct_02063c34 {
    u8 pad0[0xd0];
    UnkInfo_02063c34 *fd0;
};

struct UnkInfo_02063c60 {
    u32 f0;
    u32 type;
};

struct UnkStruct_02063c60 {
    u8 pad0[0xd0];
    UnkInfo_02063c60 *fd0;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sUiObjectsDtorNode[];

void UiObjectRegistry_ctor(u8 *p0);
void UiObjectRegistry_dtor(void);
W20MapVOwner_UiObjectRegistry_Find *UiObjectRegistry_Find(UiObjectRegistry *m, u32 key);
UnkStruct_02063c34 *UiObjectRegistry_FindText(UiObjectRegistry *m, u32 key);
UnkStruct_02063c60 *UiObjectRegistry_FindTexture(UiObjectRegistry *m, u32 key);
void UiObjectRegistry_Create(UiObjectRegistry *m, u32 id, u8 *data, u8 mode);
void UiObjectRegistry_Destroy(UiObjectRegistry *t, UnkKey_02063e34 key);
s32 UiObjectRegistry_PlayAnimTo(UiObjectRegistry *m, u32 key, s32 a, s32 b);
s32 UiObjectRegistry_PlayAnim(UiObjectRegistry *m, u32 key, s32 a, s32 b, s32 c, u8 d, s32 e, u8 f);
void UiObjectRegistry_PauseAnim(UiObjectRegistry *m, u32 key);
void UiObjectRegistry_ResumeAnim(UiObjectRegistry *m, u32 key);
BOOL UiObjectRegistry_IsAnimFinished(UiObjectRegistry *m, u32 key);
u32 UiObjectRegistry_GetObjectSize(void *a, u32 key, u8 *res);
s32 UiObjectRegistry_SetAnimProgress(UiObjectRegistry *m, u32 key, s32 a, s32 b, float t);
BOOL UiObjectRegistry_SetAnimOverrides(UiObjectRegistry *m, u32 key, s32 a);
UnkStruct_0206410c *UiObjectRegistry_FindPointer(UiObjectRegistry *m, u32 key);
UiMapNode *UiObjectRegistry_FindNode(UiObjectRegistry *t, const u32 *key);
void UiObjectRegistry_Rebalance(UiObjectRegistry *t, UiMapNode *n);
s32 UiObjectRegistry_GetNodeBalance(void *t, UiMapNode *n);
void UiObjectRegistry_UpdateNodeHeight(void *t, UiMapNode *n);
void __sinit_UiObjectRegistry_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UIOBJECTREGISTRY_H */
