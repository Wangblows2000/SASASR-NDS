#ifndef ENGINE_GRAPHICS_UI_UITEXT_H
#define ENGINE_GRAPHICS_UI_UITEXT_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Graphics/Ui/types.h"

typedef struct UiObject UiObject;
typedef struct UiText UiText;
typedef struct UiTextDef UiTextDef;
typedef struct UiTextSource UiTextSource;
typedef struct UnkArg_0206623c UnkArg_0206623c;
typedef struct UnkObj_0206623c UnkObj_0206623c;
typedef struct UnkObj_02066374 UnkObj_02066374;
typedef struct UnkObj_02066408 UnkObj_02066408;
typedef struct UnkObj_02066600_UiText_GetLineWidth UnkObj_02066600_UiText_GetLineWidth;
typedef struct UnkObj_02066654 UnkObj_02066654;
typedef struct UnkOut_02066654 UnkOut_02066654;
typedef struct UnkPt_02066654 UnkPt_02066654;
typedef struct UnkRec_0206623c UnkRec_0206623c;

struct UiText {
    /* 000 */ UiObject base;
    /* 11c */ UiTextSource *source;  /* text made at run time; replaces textDef->text while drawing */
    /* 120 */ UiTextDef *textDef;
    /* 124 */ u32 displayList[168];  /* six textured glyphs; longer texts are not stored */
    /* 3c4 */ u16 displayListLength;  /* words; 0 = draw again */
    /* 3c6 */ u16 pad_3c6;
    /* 3c8 */ u32 textHash;  /* UiText_HashString of the last dynamic text */
};

struct UnkPt_02066654 {
    s32 a[2];
};

struct UnkOut_02066654 {
    s32 v[8];
    u8 f20;
    u8 pad21;
    s16 f22;
};

struct UnkRec_0206623c {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u32 f24;
};

struct UnkArg_0206623c {
    u8 pad0[8];
    UnkRec_0206623c *f8;
    u8 *fc;
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkPt_02066654 kUiScreenSize;
extern u8 UiText_vtable[];
extern u16 sMeasureText[];

UnkObj_0206623c *UiText_ctor(UnkObj_0206623c *o, UnkArg_0206623c *a);
void UiText_ResolveLinks(s32 p0);
void UiText_ReplaceFont(UnkObj_02066374 *o, u32 key, u32 nkey);
s32 UiText_dtor(s32 p0);
s32 UiText_deletingDtor(s32 p0);
u32 UiText_HashString(const char *s);
BOOL UiText_Draw(UnkObj_02066408 *o);
s32 UiText_GetLayer(s32 p0);
s32 UiText_GetSize(void);
s32 UiText_SetString(s32 p0, s32 p1);
s32 UiText_SetStringFromPackage(s32 p0, s32 p1, s32 p2);
void UiText_GetLineWidth(UnkObj_02066600_UiText_GetLineWidth *o);
void UiText_GetBounds(UnkObj_02066654 *o, UnkOut_02066654 *out);
s32 FX_Mul_UiText(s32 a, s32 b);
s32 UiText_GetDef(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UITEXT_H */
