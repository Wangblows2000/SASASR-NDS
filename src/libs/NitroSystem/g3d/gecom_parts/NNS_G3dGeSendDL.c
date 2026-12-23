#include <nitro/types.h>
#include "base.h"

typedef struct NNSG2dCMapScanEntry NNSG2dCMapScanEntry;
typedef struct NNSG2dCharCanvas NNSG2dCharCanvas;
typedef struct NNSG2dCharWidths NNSG2dCharWidths;
typedef struct NNSG2dFont NNSG2dFont;
typedef struct NNSG2dFontCodeMap NNSG2dFontCodeMap;
typedef struct NNSG2dFontGlyph NNSG2dFontGlyph;
typedef struct NNSG2dFontInformation NNSG2dFontInformation;
typedef struct NNSG2dFontWidth NNSG2dFontWidth;
typedef struct NNSG2dGlyph NNSG2dGlyph;
typedef struct NNSiG2dCharCanvasVTable NNSiG2dCharCanvasVTable;

struct NNSG2dCharCanvas {
    /* 000 */ u8 *charBase;  /* VRAM or main memory */
    /* 004 */ int areaWidth;  /* characters */
    /* 008 */ int areaHeight;
    /* 00c */ u8 dstBpp;  /* 4 or 8 */
    /* 00d */ u8 reserved[3];
    /* 010 */ u32 param;  /* BG: characters per line; OBJ1D: bits 0-7 log2 width and 8-15 log2 height of the largest OBJ */
    /* 014 */ const NNSiG2dCharCanvasVTable *vtable;
};

typedef u16 (*NNSiG2dSplitCharCallback)(const void **ppChar);

struct NNSG2dFont {
    /* 000 */ NNSG2dFontInformation *pRes;
    /* 004 */ NNSiG2dSplitCharCallback cbCharSpliter;
};

struct NNSG2dCMapScanEntry {
    /* 000 */ u16 ccode;
    /* 002 */ u16 index;
};

struct NNSG2dCharWidths {
    /* 000 */ s8 left;  /* space before the glyph */
    /* 001 */ u8 glyphWidth;
    /* 002 */ s8 charWidth;  /* advance */
};

struct NNSG2dFontCodeMap {
    /* 000 */ u16 ccodeBegin;
    /* 002 */ u16 ccodeEnd;  /* inclusive */
    /* 004 */ u16 mappingMethod;
    /* 006 */ u16 reserved;
    /* 008 */ struct NNSG2dFontCodeMap *pNext;
    /* 00c */ union { u16 mapInfo[1]; struct { u16 num; NNSG2dCMapScanEntry entries[1]; } scan; };
};

struct NNSG2dFontGlyph {
    /* 000 */ u8 cellWidth;
    /* 001 */ u8 cellHeight;
    /* 002 */ u16 cellSize;  /* bytes per glyph */
    /* 004 */ s8 baselinePos;  /* not read here */
    /* 005 */ u8 maxCharWidth;  /* not read here */
    /* 006 */ u8 bpp;
    /* 007 */ u8 flags;  /* 0..7: rotation in bits 1-2 and bit 0 for vertical text; 0,7 to the right, 1,2 down, 3,4 to the left, 5,6 up; set to 0 for version 0100 */
    /* 008 */ u8 glyphTable[1];  /* bit stream, high bits first, value 0 transparent */
};

struct NNSG2dFontInformation {
    /* 000 */ u8 fontType;  /* not read here */
    /* 001 */ s8 linefeed;
    /* 002 */ u16 alterCharIndex;  /* glyph for characters that are not in the font */
    /* 004 */ NNSG2dCharWidths defaultWidth;
    /* 007 */ u8 encoding;  /* not read here */
    /* 008 */ NNSG2dFontGlyph *pGlyph;  /* these three are file offsets until NNSi_G2dUnpackNFT */
    /* 00c */ NNSG2dFontWidth *pWidth;
    /* 010 */ NNSG2dFontCodeMap *pMap;
};

struct NNSG2dFontWidth {
    /* 000 */ u16 indexBegin;
    /* 002 */ u16 indexEnd;  /* inclusive */
    /* 004 */ struct NNSG2dFontWidth *pNext;
    /* 008 */ NNSG2dCharWidths widthTable[1];
};

struct NNSG2dGlyph {
    /* 000 */ const NNSG2dCharWidths *pWidths;
    /* 004 */ const u8 *image;
};

struct NNSiG2dCharCanvasVTable {
    /* 000 */ void (*pDrawGlyph)(const struct NNSG2dCharCanvas *cc, const NNSG2dFont *font, int x, int y, int cl, const NNSG2dGlyph *glyph);
    /* 004 */ void (*pClear)(const struct NNSG2dCharCanvas *cc, int cl);
    /* 008 */ void (*pClearArea)(const struct NNSG2dCharCanvas *cc, int cl, int x, int y, int w, int h);
};

/* geometry command buffer state at NNS_G3dGeBuffer */

extern NNSiG2dCharCanvasVTable NNS_G3dGeBuffer;

void NNS_G3dGeFlushBuffer(void);
void NNS_G3dGeBufferOP_N(u32 op, const u32 *params, u32 n);

#pragma thumb on

extern u32 GXi_DmaId;

void simpleUnlock_(void *arg);
void MI_SendGXCommandAsyncFast(u32 ch, const void *src, u32 size, void (*cb)(void *), void *arg);
void MI_SendGXCommandAsync(u32 ch, const void *src, u32 size, void (*cb)(void *), void *arg);

static inline u32 GetCh(void) {
    return GXi_DmaId > 3 ? (u32)-1 : GXi_DmaId;
}

void NNS_G3dGeSendDL(const u32 *src, u32 size) {
    if (size < 0x100 || GXi_DmaId == (u32)-1) {
        NNS_G3dGeBufferOP_N(*src, src + 1, (size >> 2) - 1);
        return;
    }
    NNS_G3dGeFlushBuffer();
    NNS_G3dGeBuffer.pClear = 1;
    if (NNS_G3dGeBuffer.pClearArea) {
        MI_SendGXCommandAsyncFast(GetCh(), src, size, simpleUnlock_, (void *)&NNS_G3dGeBuffer.pClear);
    } else {
        MI_SendGXCommandAsync(GetCh(), src, size, simpleUnlock_, (void *)&NNS_G3dGeBuffer.pClear);
    }
}

#pragma thumb reset
