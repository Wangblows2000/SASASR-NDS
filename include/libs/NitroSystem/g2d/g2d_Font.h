#ifndef LIBS_NITROSYSTEM_G2D_G2D_FONT_H
#define LIBS_NITROSYSTEM_G2D_G2D_FONT_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSystem/g2d/types.h"

typedef struct NNSG2dCMapScanEntry NNSG2dCMapScanEntry;
typedef struct NNSG2dCharWidths NNSG2dCharWidths;
typedef struct NNSG2dFont NNSG2dFont;
typedef struct NNSG2dFontCodeMap NNSG2dFontCodeMap;
typedef struct NNSG2dFontGlyph NNSG2dFontGlyph;
typedef struct NNSG2dFontInformation NNSG2dFontInformation;
typedef struct NNSG2dFontWidth NNSG2dFontWidth;
typedef struct NNSG2dTextRect NNSG2dTextRect;
typedef struct UnkCMap_020c4544 UnkCMap_020c4544;
typedef struct UnkPair_020c4544 UnkPair_020c4544;
typedef struct UnkScan_020c4544 UnkScan_020c4544;

typedef u16 (*NNSiG2dSplitCharCallback)(const void **ppChar);

struct NNSG2dFont {
    /* 000 */ NNSG2dFontInformation *pRes;
    /* 004 */ NNSiG2dSplitCharCallback cbCharSpliter;
};

struct NNSG2dCMapScanEntry {
    /* 000 */ u16 ccode;
    /* 002 */ u16 index;
};

struct NNSG2dFontCodeMap {
    /* 000 */ u16 ccodeBegin;
    /* 002 */ u16 ccodeEnd;  /* inclusive */
    /* 004 */ u16 mappingMethod;
    /* 006 */ u16 reserved;
    /* 008 */ struct NNSG2dFontCodeMap *pNext;
    /* 00c */ union { u16 mapInfo[1]; struct { u16 num; NNSG2dCMapScanEntry entries[1]; } scan; };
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

struct UnkPair_020c4544 {
    u16 code;
    u16 index;
};

struct UnkScan_020c4544 {
    u16 num;
    UnkPair_020c4544 pairs[1];
};

struct UnkCMap_020c4544 {
    u16 start;
    u16 end;
    u16 type;
    u16 pad6;
    u32 next;
    union {
        u16 table[1];
        UnkScan_020c4544 scan;
    };
};

#ifdef __cplusplus
extern "C" {
#endif

u16 GetGlyphIndex(const UnkCMap_020c4544 *m, u16 c);
void NNS_G2dFontInitUTF16(u8 *p0, s32 p1);
u16 NNS_G2dFontFindGlyphIndex(const NNSG2dFont *f, u16 c);
const NNSG2dCharWidths *NNS_G2dFontGetCharWidthsFromIndex(const NNSG2dFont *f, u16 idx);
s32 NNSi_G2dFontGetStringWidth(const NNSG2dFont *f, s32 hSpace, const void *str, const void **pPos);
s32 NNSi_G2dFontGetTextHeight(const NNSG2dFont *f, s32 vSpace, const void *str);
NNSG2dTextRect NNSi_G2dFontGetTextRect(const NNSG2dFont *f, s32 hSpace, s32 vSpace, const void *str);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G2D_G2D_FONT_H */
