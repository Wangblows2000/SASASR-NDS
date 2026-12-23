#ifndef ENGINE_GRAPHICS_UI_UIGOURAUDRECT_H
#define ENGINE_GRAPHICS_UI_UIGOURAUDRECT_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Graphics/Ui/UiKeyframeTrack.h"
#include "engine/Graphics/Ui/UiObjectRegistry.h"
#include "engine/Graphics/Ui/types.h"
#include "engine/Resource/ParamFile.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct AccentFallback AccentFallback;
typedef struct UiColor UiColor;
typedef struct UiGouraudKeyframe UiGouraudKeyframe;
typedef struct UiGouraudRect UiGouraudRect;
typedef struct UiGouraudRectDef UiGouraudRectDef;
typedef struct UiKeyframe UiKeyframe;
typedef struct UiKeyframeTrack UiKeyframeTrack;
typedef struct UiObject UiObject;
typedef struct UiObjectRegistry UiObjectRegistry;
typedef struct UiQuad UiQuad;
typedef struct UnkObj_020619a0 UnkObj_020619a0;
typedef struct UnkStruct_020616f4 UnkStruct_020616f4;
typedef struct UnkStruct_020616f4_Res UnkStruct_020616f4_Res;
typedef struct W19TblEnt W19TblEnt;
typedef struct W19TextObj W19TextObj;

#define UI_BLOCK_MAGIC 0x44332211

typedef enum UiBlockTag {
    UIBLOCK_KFRM = 1297237579,
    UIBLOCK_OBJS = 1397375567,
    UIBLOCK_TEXT = 1415071060,
    UIBLOCK_FONT = 1414418246,
    UIBLOCK_SCNE = 1162756947,
    UIBLOCK_PTEX = 1480938576
} UiBlockTag;

typedef enum UiChannelFlags {
    UICHANNEL_POSITION = 2,
    UICHANNEL_ROTATION = 4,
    UICHANNEL_SCALE = 8,
    UICHANNEL_RED = 16,
    UICHANNEL_GREEN = 32,
    UICHANNEL_BLUE = 64,
    UICHANNEL_ALPHA = 128
} UiChannelFlags;

typedef enum UiInterpolation {
    UIINTERP_LINEAR = 0,
    UIINTERP_COSINE = 1
} UiInterpolation;

struct AccentFallback {
    /* 000 */ u16 first;
    /* 002 */ u16 last;
    /* 004 */ u16 base;
};

struct UiGouraudKeyframe {
    /* 000 */ UiKeyframe base;
    /* 028 */ UiColor corners[4];  /* r, g, b, a of each corner; alpha of corner 0 is used for the whole quad */
};

struct UiGouraudRect {
    /* 000 */ UiObject base;
    /* 11c */ UiGouraudKeyframe gouraud;
    /* 154 */ UiGouraudRectDef *rectDef;
};

struct UiGouraudRectDef {
    /* 000 */ StringKey trackKey;
    /* 004 */ StringKey pointerKey;  /* 0 in every file */
    /* 008 */ StringKey scissorKey;  /* 0 in every file */
    /* 00c */ UiKeyframeTrack *track;  /* run time */
    /* 010 */ UiObject *pointer;  /* run time, copied to UiObject+e4 */
    /* 014 */ UiObject *scissor;  /* run time, copied to UiObject+e0 */
    /* 018 */ u32 unk_18;  /* 0 in every file */
    /* 01c */ s32 layer;  /* 51..250 in the files, mostly 199 */
    /* 020 */ fx32 pivotX;
    /* 024 */ fx32 pivotY;
};

struct W19TblEnt {
    u32 f0;
    u32 f4;
};

struct UnkStruct_020616f4_Res {
    u32 f0;
    u32 f4;
    UiGouraudRectDef *f8;
    u8 *fc;
};

struct UnkStruct_020616f4 {
    void *vtbl;
    u8 pad4[0xca];
    u8 fce_lo : 6;
    u8 mode : 2;
    u8 fcf;
    UnkStruct_020616f4_Res *fd0;
    void *fd4;
    u8 padd8[0x7c];
    UiGouraudRectDef *f154;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 UiGouraudRect_vtable[];
extern u8 gUiCreateScreen;
extern UiObjectRegistry gUiObjects;

BOOL UiGouraudRect_SetAnimProgress(W19TextObj *o, u32 a, u32 b, float t);
UnkStruct_020616f4 *UiGouraudRect_ctor(UnkStruct_020616f4 *o, UnkStruct_020616f4_Res *res);
void UiGouraudRect_ResolveLinks(s32 p0);
s32 UiGouraudRect_Draw(s32 p0);
s32 UiGouraudRect_GetSize(void);
BOOL UiGouraudRect_PlayAnimTo(W19TextObj *o, u32 key, u8 x);
BOOL UiGouraudRect_PlayAnim(W19TextObj *o, u32 a, u32 b, u32 c, u8 d, u32 e, u8 f);
void UiGouraudRect_ApplyAnimFrame(W19TextObj *o);
void UiObject_UpdateTransform(void);
BOOL UiGouraudRect_SampleAnimAtLabel(W19TextObj *o, void *a, u32 key);
void UiGouraudRect_GetBounds(UnkObj_020619a0 *o, UiQuad *out);
s32 UiGouraudRect_GetDef(s32 p0);
void UiObject_SetScene(s32 p0, s32 p1);
void UiObject_ReplaceFont(void);
s32 UiObject_GetHeight(void);
s32 UiObject_GetWidth(void);
s32 UiGouraudRect_GetLayer(s32 p0);
s32 UiGouraudRect_dtor(s32 p0);
s32 UiGouraudRect_deletingDtor(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UIGOURAUDRECT_H */
