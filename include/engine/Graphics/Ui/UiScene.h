#ifndef ENGINE_GRAPHICS_UI_UISCENE_H
#define ENGINE_GRAPHICS_UI_UISCENE_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Resource/ParamFile.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct UiObject UiObject;
typedef struct UiPackage UiPackage;
typedef struct UiScene UiScene;
typedef struct UiSceneEntry UiSceneEntry;
typedef struct UiSceneRes UiSceneRes;
typedef struct W20SceneRes W20SceneRes;
typedef struct W20Scene_UiScene_CalcObjectMemorySize W20Scene_UiScene_CalcObjectMemorySize;
typedef struct W20Scene_UiScene_CreateObjects W20Scene_UiScene_CreateObjects;
typedef struct W20Scene_UiScene_DestroyObjects W20Scene_UiScene_DestroyObjects;
typedef struct W20Scene_UiScene_DisableObjects W20Scene_UiScene_DisableObjects;
typedef struct W20Scene_UiScene_EnableObjects W20Scene_UiScene_EnableObjects;
typedef struct W20Scene_UiScene_ReplaceFont W20Scene_UiScene_ReplaceFont;
typedef struct W20Scene_UiScene_SetVisible W20Scene_UiScene_SetVisible;

#define UI_ANIM_ENDLESS (-1)                /* UiObject.loopsLeft and the play count arguments */

typedef enum UiScreen {
    UI_SCREEN_TOP = 0,
    UI_SCREEN_BOTTOM = 1
} UiScreen;

struct UiScene {
    /* 000 */ s32 height;  /* AVL node of gUiSceneManager.sceneRoot */
    /* 004 */ UiScene *left;
    /* 008 */ UiScene *right;
    /* 00c */ UiScene *parent;
    /* 010 */ void *objectMemory;  /* one block for all objects of the scene */
    /* 014 */ u32 unk_14;  /* not set by the constructor, no user */
    /* 018 */ u32 objectMemorySize;
    /* 01c */ UiSceneRes *res;
    /* 020 */ StringKey key;
    /* 024 */ u32 *objectCount;  /* = &res->objectCount */
    /* 028 */ UiSceneEntry *entries;
    /* 02c */ u8 isLoaded;  /* objects exist */
    /* 02d */ u8 isAnimPaused;  /* read by UiObject_Update 02063604 */
    /* 02e */ u8 pad_2e[2];
    /* 030 */ UiPackage *package;  /* gUiCurrentPackage at construction */
};

struct UiSceneRes {
    /* 000 */ StringKey key;
    /* 004 */ u32 objectCount;
    /* 008 */ u32 unk_8;  /* 0 in all files */
    /* 00c */ StringKey *objectKeys;
    /* 010 */ fx32 width;  /* 256.0 (one scene 341.33); not read here */
    /* 014 */ fx32 height;  /* 192.0; not read here */
};

struct UiSceneEntry {
    /* 000 */ StringKey *key;  /* into UiSceneRes.objectKeys */
    /* 004 */ UiObject *object;  /* NULL while not loaded */
};

struct W20SceneRes {
    u32 f0;
    u32 count;
    u32 f8;
    u32 *keys;
};

#ifdef __cplusplus
extern "C" {
#endif

void UiSceneMapNode_ctor(u8 *p0);
UiScene *UiScene_ctor(UiScene *p, UiSceneRes *res);
s32 UiScene_dtor(u8 *p0);
void UiScene_CreateObjects(W20Scene_UiScene_CreateObjects *p, s32 a);
void UiScene_ReplaceFont(W20Scene_UiScene_ReplaceFont *p, s32 a, s32 b);
void UiScene_SetVisible(W20Scene_UiScene_SetVisible *p, s32 a);
void UiScene_DestroyObjects(W20Scene_UiScene_DestroyObjects *p);
void UiScene_CalcObjectMemorySize(W20Scene_UiScene_CalcObjectMemorySize *p);
void UiScene_GetString(u8 *p0, s32 p1);
BOOL UiScene_EnableObjects(W20Scene_UiScene_EnableObjects *p);
BOOL UiScene_DisableObjects(W20Scene_UiScene_DisableObjects *p);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UISCENE_H */
