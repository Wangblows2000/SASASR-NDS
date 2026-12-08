#ifndef W43_FONT_H
#define W43_FONT_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct W43CharWidths {
    s8 left;
    u8 glyphWidth;
    s8 charWidth;
} W43CharWidths;

typedef struct W43Cwdh {
    u16 start;
    u16 end;
    struct W43Cwdh *next;
    W43CharWidths widths[1];
} W43Cwdh;

typedef struct W43CMap {
    u16 start;
    u16 end;
    u16 type;
    u16 pad6;
    struct W43CMap *next;
} W43CMap;

typedef struct W43FontRes {
    u8 unk0;
    s8 lineFeed;
    u16 altChar;
    W43CharWidths defWidth;
    u8 pad7;
    u32 unk8;
    W43Cwdh *cwdh;
    W43CMap *cmap;
} W43FontRes;

typedef u16 (*W43GetCharFn)(const void **str);

typedef struct W43Font {
    W43FontRes *res;
    W43GetCharFn getChar;
} W43Font;

#ifdef __cplusplus
}
#endif

#endif
