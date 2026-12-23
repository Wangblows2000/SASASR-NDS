#ifndef LIBS_DWC_UTIL_UTIL_TEXT_H
#define LIBS_DWC_UTIL_UTIL_TEXT_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSystem/g2d/g2d_CharCanvas.h"
#include "libs/NitroSystem/g2d/g2d_Font.h"
#include "libs/NitroSystem/g2d/g2d_TextCanvas.h"

typedef struct DWCUtilCanvas DWCUtilCanvas;
typedef struct DWCUtilObjVramNode DWCUtilObjVramNode;
typedef struct DWCUtilStack DWCUtilStack;
typedef struct DWCUtilTask DWCUtilTask;
typedef struct DWCUtilTextWork DWCUtilTextWork;
typedef struct Def_0208d0f8 Def_0208d0f8;
typedef struct Def_0208d204 Def_0208d204;
typedef struct Ent_0208d0f8 Ent_0208d0f8;
typedef struct Ent_0208d204 Ent_0208d204;
typedef struct Info_0208d204 Info_0208d204;
typedef struct NNSG2dCharCanvas NNSG2dCharCanvas;
typedef struct NNSG2dFont NNSG2dFont;
typedef struct NNSG2dFontGlyph NNSG2dFontGlyph;
typedef struct NNSG2dTextCanvas NNSG2dTextCanvas;
typedef struct UnkDim_0208cf4c UnkDim_0208cf4c;
typedef struct UnkObj_0208d098 UnkObj_0208d098;
typedef struct UnkStruct_0208d0f8 UnkStruct_0208d0f8;
typedef struct UnkStruct_0208d204 UnkStruct_0208d204;

struct DWCUtilCanvas {
    /* 000 */ NNSG2dCharCanvas charCanvas;  /* size 18: +0 charBase, +4 areaWidth, +8 areaHeight, +c dstBpp, +10 param, +14 vtable {draw glyph, clear, clear area} */
    /* 018 */ NNSG2dTextCanvas textCanvas;  /* size 10: +18 canvas, +1c font, +20 hSpace (1), +24 vSpace (1) */
    /* 028 */ union { struct { struct DWCUtilObjVramNode *vram; u16 charNumber; u8 width; u8 height; } obj; struct { void *buffer; struct DWCUtilTask *uploadTask; } bg; } u;
};

struct DWCUtilTextWork {
    /* 000 */ NNSG2dFont fonts[2];  /* size 8 each; [0] text font kc_m or lc_m, [1] small font lc_s */
    /* 010 */ DWCUtilCanvas objCanvases[0x20];
    /* 610 */ DWCUtilCanvas bgCanvases[2];  /* by screen */
    /* 670 */ DWCUtilStack *freeObjCanvases;
    /* 674 */ void *fontFiles[2];
    /* 67c */ u8 isUploadNeeded[2];  /* by screen; the address is the argument of the upload task */
    /* 67e */ u8 pad_67e[2];
};

struct UnkDim_0208cf4c { u16 v; u16 pad; };

struct UnkObj_0208d098 {
    u8 pad0[0x28];
    void *f28;          /* 0x28 */
    u32 f2c;            /* 0x2c */
};

struct Def_0208d0f8 { u8 pad0[8]; NNSG2dFontGlyph *f8; };

struct Ent_0208d0f8 { Def_0208d0f8 *f0; };

struct UnkStruct_0208d0f8 {
    u8 pad0[0x18];
    u8 f18[4];
    Ent_0208d0f8 *f1c;
};

struct Info_0208d204 { u8 pad0[7]; u8 b7; };

struct Def_0208d204 { u8 pad0[8]; Info_0208d204 *f8; };

struct Ent_0208d204 { Def_0208d204 *f0; };

struct UnkStruct_0208d204 {
    u8 pad0[0x18];
    u8 f18[4];
    Ent_0208d204 *f1c;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u16 kBgCharNumbers_util_text[];
extern UnkDim_0208cf4c kBgCanvasSizes_util_text[];
extern UnkDim_0208cf4c data_020fdee2[];
extern const char *sFontPathsKorean_util_text[];
extern const char *sFontPaths_util_text[];
extern DWCUtilTextWork *sWork_util_text;

void DWCUtilText_Init(void);
void DWCUtilText_Shutdown(void);
DWCUtilCanvas *DWCUtilText_CreateObjCanvas(s32 screen, s32 w, s32 h, u16 a3, u32 *out, s32 idx);
void DWCUtilText_DestroyObjCanvas(u8 *p0);
DWCUtilCanvas *DWCUtilText_CreateBgCanvas(s32 idx, u32 obj);
void DWCUtilText_UploadTask(void *task, u8 *flag);
void DWCUtilText_DestroyBgCanvas(UnkObj_0208d098 *o);
void DWCUtilText_DestroyBgCanvasOfScreen(s32 p0);
void DWCUtilText_DrawText(UnkStruct_0208d0f8 *self, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
void DWCUtilText_DrawChar(void *dst, s32 x, s32 y, s32 a3, u16 ch, s32 idx);
void DWCUtilText_DrawFixedPitch(void *dst, s32 x, s32 y, s32 a3, s32 w, const u16 *str, s32 idx);
void DWCUtilText_DrawTextRect(UnkStruct_0208d204 *self, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7);
void DWCUtilText_Clear(u8 *p0, s32 p1);
void DWCUtilText_ArrangeObj(DWCUtilCanvas *src, s32 a1, s32 a2, void *obj, u32 prio);
void DWCUtilText_RequestUpload(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_TEXT_H */
