#ifndef ENGINE_GRAPHICS_UI_UIPOINTER_H
#define ENGINE_GRAPHICS_UI_UIPOINTER_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Graphics/Ui/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct UiKeyframeTrack UiKeyframeTrack;
typedef struct UiObject UiObject;
typedef struct UiPointer UiPointer;
typedef struct UiPointerDef UiPointerDef;
typedef struct UnkArg_02066f08 UnkArg_02066f08;
typedef struct UnkObj_02066f08 UnkObj_02066f08;
typedef struct UnkObj_02066f94 UnkObj_02066f94;
typedef struct UnkRec_02066f08 UnkRec_02066f08;

struct UiPointer {
    /* 000 */ UiObject base;
    /* 11c */ u8 pad_11c[0x40];
    /* 15c */ UiPointerDef *pointerDef;
};

struct UiPointerDef {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ u32 trackKey;  /* 00 */
    /* 008 */ UiKeyframeTrack *track;
    /* 00c */ s32 layer;
    /* 010 */ fx32 pivotX;
    /* 014 */ fx32 pivotY;
};

struct UnkRec_02066f08 {
    u32 f0;
    u32 f4;
};

struct UnkArg_02066f08 {
    u8 pad0[8];
    UnkRec_02066f08 *f8;
    u8 *fc;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 UiPointer_vtable[];

UnkObj_02066f08 *UiPointer_ctor(UnkObj_02066f08 *o, UnkArg_02066f08 *a);
s32 UiPointer_dtor(s32 p0);
s32 UiPointer_deletingDtor(s32 p0);
s32 UiPointer_Draw(void);
s32 UiPointer_GetSize(void);
BOOL UiPointer_ContainsPoint(UnkObj_02066f94 *o, s32 px, s32 py);
s32 UiPointer_GetDef(s32 p0);
void UiPointer_AddToDrawList(void);
void UiPointer_ResolveLinks(void);
s32 UiPointer_GetLayer(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UIPOINTER_H */
