#ifndef LIBS_NITROSYSTEM_G2D_G2D_TEXTCANVAS_H
#define LIBS_NITROSYSTEM_G2D_G2D_TEXTCANVAS_H

#include <nitro/types.h>
#include "base.h"

typedef struct NNSG2dCharCanvas NNSG2dCharCanvas;
typedef struct NNSG2dFont NNSG2dFont;
typedef struct NNSG2dTextCanvas NNSG2dTextCanvas;
typedef struct NNSiG2dTextDirection NNSiG2dTextDirection;
typedef struct UnkDir_020c5490 UnkDir_020c5490;

struct NNSG2dTextCanvas {
    /* 000 */ const NNSG2dCharCanvas *pCanvas;
    /* 004 */ const NNSG2dFont *pFont;
    /* 008 */ int hSpace;  /* between characters */
    /* 00c */ int vSpace;  /* between lines */
};

struct NNSiG2dTextDirection {
    /* 000 */ s8 x;
    /* 001 */ s8 y;
};

struct UnkDir_020c5490 {
    s8 x;
    s8 y;
    u16 pad;
};

#ifdef __cplusplus
extern "C" {
#endif

void NNSi_G2dTextCanvasDrawString(const NNSG2dTextCanvas *tc, s32 x, s32 y, u32 color, const void *str, const void **pPos, NNSiG2dTextDirection dir);
void NNSi_G2dTextCanvasDrawTextAlign(const NNSG2dTextCanvas *tc, s32 x, s32 y, s32 width, u32 color, u32 flags, const void *str, NNSiG2dTextDirection dir);
void NNSi_G2dTextCanvasDrawText(const NNSG2dTextCanvas *tc, s32 x, s32 y, u32 color, u32 flags, const void *str, NNSiG2dTextDirection dir);
void NNSi_G2dTextCanvasDrawTextRect(const NNSG2dTextCanvas *tc, s32 x, s32 y, u32 color, s32 areaH, u32 p5, u32 flags, const void *str, NNSiG2dTextDirection dir);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G2D_G2D_TEXTCANVAS_H */
