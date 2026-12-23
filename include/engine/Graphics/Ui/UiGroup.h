#ifndef ENGINE_GRAPHICS_UI_UIGROUP_H
#define ENGINE_GRAPHICS_UI_UIGROUP_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Graphics/Ui/types.h"
#include "engine/Resource/ParamFile.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef union MtxFx33 MtxFx33;
typedef struct UiColor UiColor;
typedef struct UiGroup UiGroup;
typedef struct UiGroupDef UiGroupDef;
typedef struct UiKeyframe UiKeyframe;
typedef struct UiKeyframeTrack UiKeyframeTrack;
typedef struct UiObject UiObject;
typedef struct UnkObj_0206202c UnkObj_0206202c;
typedef struct UnkObj_020625d4 UnkObj_020625d4;
typedef struct UnkPt_020625d4 UnkPt_020625d4;
typedef struct UnkQuad_020625d4 UnkQuad_020625d4;
typedef struct UnkRes_02061b64 UnkRes_02061b64;
typedef struct UnkStruct_02061b64_UiGroup_ctor UnkStruct_02061b64_UiGroup_ctor;
typedef struct W19Group_UiGroup_Disable W19Group_UiGroup_Disable;
typedef struct W19Group_UiGroup_Enable W19Group_UiGroup_Enable;
typedef struct W19Group_UiGroup_GetSize W19Group_UiGroup_GetSize;
typedef struct W19Group_UiGroup_Hide W19Group_UiGroup_Hide;
typedef struct W19Group_UiGroup_Init W19Group_UiGroup_Init;
typedef struct W19Group_UiGroup_IsShownByAnim W19Group_UiGroup_IsShownByAnim;
typedef struct W19Group_UiGroup_MarkDirty W19Group_UiGroup_MarkDirty;
typedef struct W19Group_UiGroup_PauseAnim W19Group_UiGroup_PauseAnim;
typedef struct W19Group_UiGroup_ReplaceFont W19Group_UiGroup_ReplaceFont;
typedef struct W19Group_UiGroup_Reset W19Group_UiGroup_Reset;
typedef struct W19Group_UiGroup_ResolveLinks W19Group_UiGroup_ResolveLinks;
typedef struct W19Group_UiGroup_ResumeAnim W19Group_UiGroup_ResumeAnim;
typedef struct W19Group_UiGroup_SetScene W19Group_UiGroup_SetScene;
typedef struct W19Group_UiGroup_Show W19Group_UiGroup_Show;
typedef struct W19Group_UiGroup_Shutdown W19Group_UiGroup_Shutdown;
typedef struct W19Group_UiGroup_StartAnim W19Group_UiGroup_StartAnim;
typedef struct W19Group_UiGroup_Update W19Group_UiGroup_Update;
typedef struct W19Group_UiGroup_UpdateTransform W19Group_UiGroup_UpdateTransform;

struct UiGroup {
    /* 000 */ UiObject base;
    /* 11c */ UiGroupDef *groupDef;
    /* 120 */ UiObject **children;  /* groupDef->childCount pointers, may hold null */
    /* 124 */ MtxFx33 matrix;  /* 124..154 is used as an MtxFx43; row vectors, pixels in fx32 */
    /* 148 */ fx32 translationX;  /* rounded to whole pixels before the parent matrix is applied */
    /* 14c */ fx32 translationY;
    /* 150 */ fx32 translationZ;  /* 0 */
    /* 154 */ UiColor color;  /* own colour times the colour of the parents; written back to current.r..a when there is a parent */
};

struct UiGroupDef {
    /* 000 */ StringKey trackKey;
    /* 004 */ StringKey pointerKey;  /* 0 in every file */
    /* 008 */ UiKeyframeTrack *track;  /* run time */
    /* 00c */ UiObject *pointer;  /* run time */
    /* 010 */ s32 layer;  /* 100 in nearly all files, otherwise 150..255 */
    /* 014 */ fx32 pivotX;  /* added to the position before rotation and scale */
    /* 018 */ fx32 pivotY;
    /* 01c */ u32 childCount;
    /* 020 */ StringKey *childKeys;
};

struct UnkPt_020625d4 {
    s32 x;
    s32 y;
};

struct UnkQuad_020625d4 {
    UnkPt_020625d4 p0;
    UnkPt_020625d4 p1;
    UnkPt_020625d4 p2;
    UnkPt_020625d4 p3;
    u8 f20;
    u16 f22;
};

struct UnkRes_02061b64 {
    u32 f0;
    u32 f4;
    UiGroupDef *f8;
    u8 *fc;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 UiGroup_vtable[];

UnkStruct_02061b64_UiGroup_ctor *UiGroup_ctor(UnkStruct_02061b64_UiGroup_ctor *o, UnkRes_02061b64 *res);
void UiKeyframe_Copy(UiKeyframe *d, const UiKeyframe *s);
s32 UiGroup_dtor(u8 *p0);
s32 UiGroup_deletingDtor(u8 *p0);
void UiGroup_ResolveLinks(W19Group_UiGroup_ResolveLinks *g);
void UiObject_ResolveLinks(void);
void UiGroup_ReplaceFont(W19Group_UiGroup_ReplaceFont *g, u32 a, u32 b);
void UiGroup_Init(W19Group_UiGroup_Init *g);
void UiGroup_Shutdown(W19Group_UiGroup_Shutdown *g);
void UiGroup_StartAnim(W19Group_UiGroup_StartAnim *g, u32 a, u32 b, u32 c, u32 d, u32 e, u8 f);
void UiGroup_PauseAnim(W19Group_UiGroup_PauseAnim *g);
void UiGroup_ResumeAnim(W19Group_UiGroup_ResumeAnim *g);
void UiGroup_SetScene(W19Group_UiGroup_SetScene *g, u32 a);
void UiGroup_Update(W19Group_UiGroup_Update *g);
void UiGroup_ComputeTransform(UnkObj_0206202c *o);
s32 UiGroup_GetDef(s32 p0);
s32 UiGroup_Draw(void);
void UiGroup_AddToDrawList(void);
void UiGroup_RemoveFromDrawList(void);
s32 UiGroup_GetSize(W19Group_UiGroup_GetSize *g);
void UiGroup_Show(W19Group_UiGroup_Show *g, u32 a);
void UiGroup_ShowAll(u8 *p0);
void UiGroup_Hide(W19Group_UiGroup_Hide *g, u32 a);
void UiGroup_HideAll(u8 *p0);
void UiGroup_Reset(W19Group_UiGroup_Reset *g);
void UiGroup_MarkDirty(W19Group_UiGroup_MarkDirty *g);
void UiGroup_UpdateTransform(W19Group_UiGroup_UpdateTransform *g);
void UiGroup_Enable(W19Group_UiGroup_Enable *g);
void UiGroup_Disable(W19Group_UiGroup_Disable *g);
BOOL UiGroup_IsShownByAnim(W19Group_UiGroup_IsShownByAnim *g);
void UiGroup_GetPosition(s32 p0, u8 *p1);
void UiGroup_GetBounds(UnkObj_020625d4 *o, UnkQuad_020625d4 *out);
s32 UiGroup_GetLayer(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UIGROUP_H */
