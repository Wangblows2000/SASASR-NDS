#ifndef ENGINE_GRAPHICS_UI_UISCENEMANAGER_H
#define ENGINE_GRAPHICS_UI_UISCENEMANAGER_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Graphics/Ui/UiDrawLayer.h"
#include "engine/Graphics/Ui/UiScene.h"
#include "engine/Graphics/Ui/types.h"
#include "engine/Resource/ParamFile.h"

typedef struct UiDrawLayer UiDrawLayer;
typedef struct UiListNode UiListNode;
typedef struct UiPoint UiPoint;
typedef struct UiScene UiScene;
typedef struct UiSceneBlock UiSceneBlock;
typedef struct UiSceneManager UiSceneManager;
typedef struct UiSceneManager_part UiSceneManager_part;
typedef struct UiSceneRes UiSceneRes;
typedef struct UnkEnt_020648f8 UnkEnt_020648f8;
typedef struct UnkInfo_02064de0 UnkInfo_02064de0;
typedef struct UnkMgr_02064a0c UnkMgr_02064a0c;
typedef struct UnkNode_02064f34 UnkNode_02064f34;
typedef struct UnkTree_02064878 UnkTree_02064878;
typedef struct UnkTree_02064f04 UnkTree_02064f04;
typedef struct W20MapBase0 W20MapBase0;

typedef enum UiSceneKey {
    SCENE_GLOBAL_TOP = 967398285,
    SCENE_GLOBAL_BOT = 2289923346,
    SCENE_STRING_SCENE = 3750957659
} UiSceneKey;

struct UiSceneBlock {
    /* 000 */ u32 count;
    /* 004 */ UiSceneRes scenes[1];
};

struct UiSceneManager_part {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ UiListNode *updateHead;
    /* 008 */ UiListNode *updateTail;
    /* 00c */ UiDrawLayer defaultLayer;
    /* 038 */ UiDrawLayer *layers;  /* root of a tree by key */
    /* 03c */ StringKey createLayerKey;  /* layer key given to new objects */
};

/* static_cast from the embedded node base (at +4) to the owner */
struct W20MapBase0 {
    u32 f0;
};

struct UnkTree_02064878 {
    UiScene *root;
};

struct UnkTree_02064f04 {
    UiScene *root;
};

struct UnkInfo_02064de0 {
    UiPoint a;
    UiPoint b;
    UiPoint c;
    UiPoint d;
    u8 e;
    u8 pad21;
    u16 f;
};

struct UnkMgr_02064a0c {
    u8 pad0[0x3c];
    u32 f3c;
};

struct UnkNode_02064f34 {
    s32 height;
    UnkNode_02064f34 *left;
    UnkNode_02064f34 *right;
    UnkNode_02064f34 *parent;
    u32 key;
};

struct UnkEnt_020648f8 {
    u32 key;
    u8 pad4[0x14];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sUiSceneManagerDtorNode[];

s32 UiSceneManager_ctor(u8 *p0);
s32 UiSceneManager_dtor(s32 p0);
void UiSceneManager_AddScenes(UnkTree_02064878 *t, u32 *data);
void UiSceneManager_RemoveScenes(UiSceneManager *t, UnkEnt_020648f8 *e);
BOOL UiSceneManager_LoadScene(UnkMgr_02064a0c *p, u32 key, s32 a, s32 b);
void UiSceneManager_ReplaceFont(void *p, u32 key, s32 a, s32 b);
void UiSceneManager_UnloadScene(void *p, u32 key);
s32 UiSceneManager_PlayAnimTo(void *p, u32 key, s32 a, s32 b);
void UiSceneManager_JumpToLabel(s32 p0, s32 p1, s32 p2, s32 p3);
s32 UiSceneManager_PlayAnim(void *p, u32 key, s32 a, s32 b, u8 c, u8 d);
s32 UiSceneManager_PlayLoopingAnim(void *p, u32 key, s32 a, s32 b, s32 c, u8 d, s32 e, u8 f);
s32 UiSceneManager_SetAnimProgress(void *p, u32 key, s32 a, s32 b, float t);
void UiSceneManager_PauseAnim(s32 p0, s32 p1);
void UiSceneManager_ResumeAnim(s32 p0, s32 p1);
void UiSceneManager_Update(UiSceneManager *l);
BOOL UiSceneManager_IsAnimFinished(s32 p0, s32 p1);
void UiSceneManager_Draw(s32 p0, s32 p1);
s32 UiSceneManager_ShowObject(s32 p0, s32 p1, s32 p2);
s32 UiSceneManager_HideObject(s32 p0, s32 p1, s32 p2);
s32 UiSceneManager_EditTransform(s32 p0, s32 p1);
s32 UiSceneManager_FindObject(s32 p0, s32 p1);
s32 UiSceneManager_SetTextSource(s32 p0, s32 p1, s32 p2);
s32 UiSceneManager_SetText(s32 p0, s32 p1, s32 p2);
s32 UiSceneManager_SetTextFromScene(void *p, u32 key, s32 a, u32 key2);
s32 UiSceneManager_SetTexture(s32 p0, s32 p1, s32 p2);
BOOL UiSceneManager_SetAnimOverrides(s32 p0, s32 p1, s32 p2);
s32 UiSceneManager_GetString(void *p, u32 key, s32 a);
BOOL UiSceneManager_PauseScene(void *p, u32 key);
BOOL UiSceneManager_ResumeScene(void *p, u32 key);
u8 UiSceneManager_IsSceneLoaded(void *p, u32 key);
BOOL UiSceneManager_DisableScene(void *p, u32 key);
BOOL UiSceneManager_EnableScene(void *p, u32 key);
s32 UiSceneManager_GetText(s32 p0, s32 p1);
s32 UiSceneManager_IsPointInHitArea(s32 p0, s32 p1, s32 p2, s32 p3);
s32 UiSceneManager_IsPointInPointer(s32 p0, s32 p1, s32 p2, s32 p3);
BOOL UiSceneManager_GetObjectBounds(void *p, u32 key, UnkInfo_02064de0 *out);
void UiSceneManager_SwapTexture(s32 p0, s32 p1, s32 p2, s32 p3);
void UiSceneManager_LoadTextureFile(s32 p0, s32 p1, s32 p2, s32 p3);
s32 UiSceneManager_IsTextureLoading(s32 p0, s32 p1);
UiScene *UiSceneManager_FindScene(UnkTree_02064f04 *t, const u32 *key);
void UiSceneManager_Rebalance(UiSceneManager *t, UnkNode_02064f34 *n);
s32 UiSceneManager_GetNodeBalance(void *t, UiScene *n);
void UiSceneManager_UpdateNodeHeight(void *t, UiScene *n);
void __sinit_UiSceneManager_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UISCENEMANAGER_H */
