#ifndef ENGINE_GRAPHICS_UI_UIOBJECT_H
#define ENGINE_GRAPHICS_UI_UIOBJECT_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Graphics/Ui/types.h"

typedef struct Obj_02063404 Obj_02063404;
typedef struct UiMapNode UiMapNode;
typedef struct UiObject UiObject;
typedef struct UiSceneManager UiSceneManager;
typedef struct UnkObj_020636b8 UnkObj_020636b8;
typedef struct UnkStruct_020632c8 UnkStruct_020632c8;
typedef struct UnkStruct_020633d8 UnkStruct_020633d8;
typedef struct W19TextObj W19TextObj;
typedef struct W20Obj W20Obj;

struct UnkStruct_020632c8 {
    void *vtbl;
    u8 pad4[0x18 - 4];
    void *f18;
    u8 pad1c[0x24 - 0x1c];
    void *f24;
    u8 pad28[0x6c - 0x28];
    u32 f6c[4];
    u32 f7c[4];
    u32 f8c[4];
    u32 f9c[4];
    u32 fac[4];
    u8 fbc[4];
    u16 fc0;
    u8 padc2[2];
    u8 fc4;
    u8 padc5[3];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 mode : 2;
    u8 fcf : 8;
    void *fd0;
    void *fd4;
    void *fd8;
    u8 paddc[0xe0 - 0xdc];
    void *fe0;
    u8 pade4[0xe8 - 0xe4];
    void *fe8;
    void *fec;
    u32 ff0[1];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 UiObject_vtable[];
extern UiSceneManager gUiSceneManager;

s32 UiObject_ctor(u8 *p0);
void UiObjectMapNode_ctor(u8 *p0);
void UiDrawListNode_ctor(u8 *p0);
void UiUpdateListNode_ctor(u8 *p0);
UiObject *UiObject_dtor(UiObject *o);
UiObject *UiObject_deletingDtor(UiObject *o);
UiObject *UiObject_dtorBase(UiObject *o);
void UiObject_InitState(UnkStruct_020632c8 *o, void *res);
UiMapNode *UiSceneManager_FindDrawLayer(UiSceneManager *t, u32 key);
s32 UiObject_IsAnimFinished(s32 p0);
void UiObject_Init(UnkStruct_020633d8 *o);
void UiObject_Shutdown(Obj_02063404 *o);
BOOL UiObject_PlayAnim(W19TextObj *o, u32 a, u32 b, u32 c, u8 d, u32 e, u8 f);
BOOL UiObject_PlayAnimTo(W19TextObj *o, u32 key, u32 x);
BOOL UiObject_SetAnimProgress(W19TextObj *o, u32 a, u32 b, float t);
void UiObject_StartAnim(W20Obj *p, s32 a, s32 b, s32 c, u8 d, s32 e);
void UiObject_PauseAnim(u8 *p0);
void UiObject_ResumeAnim(u8 *p0);
void UiObject_Update(W20Obj *p);
void UiObject_StepAnim(UnkObj_020636b8 *o);
void UiObject_Reset(W20Obj *p);
void UiObject_AddToUpdateList(W20Obj *p);
void UiObject_RemoveFromUpdateList(u8 *p0);
s32 UiObject_AddToDrawList(s32 p0);
void UiObject_RemoveFromDrawList(s32 p0);
BOOL UiObject_SampleAnimAtLabel(W20Obj *p, s32 a, s32 b);
BOOL UiObject_SampleAnimAtFrame(W20Obj *p, s32 a, s32 b);
void UiObject_ApplyAnimFrame(W20Obj *p);
void UiObject_SetAnimOverrides(W20Obj *p, u8 a);
void UiObject_Show(W20Obj *p, s32 a);
void UiObject_ShowAll(u8 *p0);
void UiObject_Hide(u8 *p0);
void UiObject_HideAll(u8 *p0);
u8 *UiObject_EditTransform(W20Obj *p);
s32 UiObject_IsShownByAnim(s32 p0);
void UiObject_Enable(W20Obj *p);
void UiObject_Disable(W20Obj *p);
void UiObject_GetPosition(W20Obj *p, s32 *out);
float UiObject_GetDepth(u8 *p0);
void UiObject_GetBounds(s32 p0, u8 *p1);
u32 _fadd(u32 a, u32 b);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UIOBJECT_H */
