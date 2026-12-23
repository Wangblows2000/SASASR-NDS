#ifndef ENGINE_GRAPHICS_UI_UIRENDERER_H
#define ENGINE_GRAPHICS_UI_UIRENDERER_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Col4_020681b0 Col4_020681b0;
typedef struct Font_02068574 Font_02068574;
typedef struct Idx_020681b0 Idx_020681b0;
typedef struct Info_020681b0 Info_020681b0;
typedef struct Mtx_02068574 Mtx_02068574;
typedef struct Obj_020681b0 Obj_020681b0;
typedef struct Obj_02068da4 Obj_02068da4;
typedef struct Parent_020681b0 Parent_020681b0;
typedef struct Rect_020681b0 Rect_020681b0;
typedef struct Src_02068574 Src_02068574;
typedef struct Style_02068574 Style_02068574;
typedef struct UiFont UiFont;
typedef struct UiKeyframeTrack UiKeyframeTrack;
typedef struct UiPointer UiPointer;
typedef struct UiRenderState UiRenderState;
typedef struct UiScissor UiScissor;
typedef struct UiTextDef UiTextDef;
typedef struct UiTextureDef UiTextureDef;
typedef struct UiTextureEntry UiTextureEntry;
typedef struct UiVertex UiVertex;
typedef struct UnkParent_02067d3c UnkParent_02067d3c;
typedef struct UnkSrc_02067d3c UnkSrc_02067d3c;
typedef struct UnkXform_02067c40 UnkXform_02067c40;
typedef struct UnkXform_02067d3c UnkXform_02067d3c;
typedef struct Vec2_02068da4 Vec2_02068da4;

struct UiRenderState {
    /* 000 */ fx32 projectionScale;  /* starts at 1.0, minus 20h per layer change, stops at 20h */
    /* 004 */ fx32 vertexZ;  /* 1.0 */
    /* 008 */ s32 currentLayer;  /* 999999 = none yet */
};

struct UiTextDef {
    /* 000 */ u32 fontKey;
    /* 004 */ u32 stringKey;
    /* 008 */ u32 trackKey;  /* same as the object key */
    /* 00c */ u32 pointerKey;  /* PNTR object, 0 = none */
    /* 010 */ u32 scissorKey;  /* SCIS object, 0 = none */
    /* 014 */ UiFont *font;
    /* 018 */ const char *text;  /* UTF-8 */
    /* 01c */ UiKeyframeTrack *track;
    /* 020 */ UiPointer *pointer;
    /* 024 */ UiScissor *scissor;  /* its rectangle is the wrap width */
    /* 028 */ u16 align;  /* UiTextAlign */
    /* 02a */ u8 wrapToScissor;
    /* 02b */ u8 fitToWidth;  /* shrink glyphs in x when the widest line is over maxWidth */
    /* 02c */ fx32 maxWidth;  /* 1.0 = screen width; most are 1600 = 100 pixels */
    /* 030 */ u32 unk_30;  /* 0 in all files, not read here */
    /* 034 */ u32 unk_34;  /* 0 in all files, not read here */
    /* 038 */ s32 layer;
    /* 03c */ fx32 pivotX;
    /* 040 */ fx32 pivotY;
};

struct UiTextureDef {
    /* 000 */ u32 textureKey;
    /* 004 */ u32 unk_04;  /* UI_KEY_EMPTY in all files, not read */
    /* 008 */ u32 trackKey;
    /* 00c */ u32 pointerKey;
    /* 010 */ u32 scissorKey;  /* 0 in all files */
    /* 014 */ UiTextureEntry *texture;
    /* 018 */ u32 unk_18;  /* 0 in all files, not read here */
    /* 01c */ UiKeyframeTrack *track;
    /* 020 */ UiPointer *pointer;
    /* 024 */ UiScissor *scissor;
    /* 028 */ u32 unk_28;  /* 1 in all files, not read here */
    /* 02c */ u32 unk_2c;  /* 0 in all files, not read here */
    /* 030 */ s32 layer;
    /* 034 */ fx32 pivotX;
    /* 038 */ fx32 pivotY;
};

struct UiVertex {
    /* 000 */ s16 x;  /* 4.12, 1.0 = 256 pixels */
    /* 002 */ s16 y;
    /* 004 */ s16 z;
    /* 006 */ u16 pad_6;
    /* 008 */ u32 uv;  /* two 12.4 values */
    /* 00c */ u16 color;  /* BGR555 */
    /* 00e */ u16 pad_e;
};

struct UnkXform_02067c40 {
    u8 pad0[0xc];
    s32 fc;
    s32 f10;
    u8 pad14[0xc];
    s32 f20;
};

struct Idx_020681b0 { u16 v[4]; };

struct Col4_020681b0 { u8 r, g, b, a; };

struct Obj_020681b0 {
    u8 pad0[0x14];
    fx32 sx;
    fx32 sy;
    u8 pad1c[0x28 - 0x1c];
    Col4_020681b0 col[4];
};

struct Rect_020681b0 {
    u8 pad0[0xc];
    s32 fc;
    s32 f10;
};

struct Info_020681b0 {
    u8 pad0[0xc];
    Rect_020681b0 *rect;
    u8 pad10[0x1c - 0x10];
    void *f1c;
    s32 w;
    s32 h;
};

struct Parent_020681b0 {
    u8 pad0[0x38];
    Col4_020681b0 c;
    u8 pad3c[0x124 - 0x3c];
    s32 m[9];
    s32 tx;
    s32 ty;
};

struct Mtx_02068574 {
    s32 m[12];
};

struct Font_02068574 {
    u8 pad0[8];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 padc[0x14 - 0xc];
    s32 f14;
    s32 f18;
};

struct Style_02068574 {
    u8 pad0[0x38];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad3c[0x124 - 0x3c];
    Mtx_02068574 mtx;
};

struct UnkXform_02067d3c {
    u8 pad0[8];
    u8 f8;
    u8 f9;
    u8 fa;
    u8 fb;
    u8 padc[8];
    s32 f14;
    s32 f18;
};

struct UnkParent_02067d3c {
    u8 pad0[0x38];
    u8 f38;
    u8 f39;
    u8 f3a;
    u8 f3b;
    u8 pad3c[0x124 - 0x3c];
    u8 f124[0x24];
    s32 f148;
    s32 f14c;
};

struct Vec2_02068da4 {
    s32 x;
    s32 y;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Idx_020681b0 kGouraudCornerOrder;
extern s32 kIdentityMtx43[12];
extern u8 gUiTextures[];
extern UiRenderState sUiRenderState;
extern s32 sUiScaledProjection[16];
extern s32 sUiProjection[16];
extern u16 sDrawTextUtf8[];
extern u16 sDrawTextUtf16[];
extern u32 gUiDevice_polygonId;

void UiRenderer_SetLayer(s32 v);
s32 UiRenderer_MulColorTo5Bit(s32 a, s32 b);
s32 UiRenderer_MulColor(s32 a, s32 b);
s32 UiRenderer_HasTexture(s32 package, u32 key);
void UiRenderer_Init(void);
void UiRenderer_Shutdown(void);
void UiRenderer_Begin(void);
void UiRenderer_End(void);
void UiRenderer_BuildMatrix(s32 *m, UnkXform_02067c40 *x, s32 w, s32 h);
void UiRenderer_DrawTexture(const UnkXform_02067d3c *a, const UnkParent_02067d3c *p, UnkSrc_02067d3c *src, u32 e, u16 *f);
BOOL UiRenderer_IsTranslationOnly(const s32 *m);
void UiRenderer_DrawGouraudRect(const Obj_020681b0 *o, Parent_020681b0 *parent, Info_020681b0 *info);
void UiRenderer_DrawMessageBox(void);
s32 UiRenderer_GetLineLength(const u16 *s);
void UiRenderer_DrawText(Font_02068574 *font, const Style_02068574 *style, UiTextDef *ctx, Src_02068574 *src, s32 a4, s32 a5, u16 *cnt);
void UiRenderer_GetClipRect(Obj_02068da4 *o, Vec2_02068da4 *p0, Vec2_02068da4 *p1);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UIRENDERER_H */
