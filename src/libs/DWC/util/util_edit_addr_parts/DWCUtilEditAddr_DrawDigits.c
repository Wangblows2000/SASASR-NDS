#include <nitro/types.h>
#include "base.h"

typedef struct DWCUtilArea DWCUtilArea;
typedef struct DWCUtilGlyph DWCUtilGlyph;
typedef struct UnkObj_02120304_DWCUtilEditAddr_DrawDigits UnkObj_02120304_DWCUtilEditAddr_DrawDigits;
typedef struct UnkPos_020837dc UnkPos_020837dc;

struct DWCUtilArea {
    /* 000 */ u16 x;
    /* 002 */ u16 y;
    /* 004 */ u16 w;
    /* 006 */ u16 h;
};

struct DWCUtilGlyph {
    /* 000 */ u16 ch;
    /* 002 */ u16 terminator;
    /* 004 */ DWCUtilArea area;
};

struct UnkPos_020837dc {
    u16 x;
    u16 y;
    u16 w;
};

struct UnkObj_02120304_DWCUtilEditAddr_DrawDigits {
    void *win;      /* 0x00 */
    void *oam;      /* 0x04 */
    u8 text[0x20];  /* 0x08 */
};

#pragma thumb on

extern UnkObj_02120304_DWCUtilEditAddr_DrawDigits *sWork_util_edit_addr;
extern UnkPos_020837dc kDigitPosition_util_edit_addr;
extern u8 kDigitX_util_edit_addr[];
void DWCUtilText_Clear(void *w, s32 a);
void DWCUtilText_DrawTextRect(void *w, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, DWCUtilGlyph *g);
void DWCUtilText_RequestUpload(void *w);

void DWCUtilEditAddr_DrawDigits(void) {
    DWCUtilGlyph g;
    s32 i;
    u8 x;
    *(UnkPos_020837dc *)&g.area = kDigitPosition_util_edit_addr;
    *(volatile u16 *)&g.area.w = 0xb;
    g.area.h = 0x10;
    DWCUtilText_Clear(sWork_util_edit_addr->win, 0);
    g.terminator = 0;
    for (i = 0; i < 0xc; i++) {
        g.ch = sWork_util_edit_addr->text[i];
        x = kDigitX_util_edit_addr[i];
        g.area.x = x;
        DWCUtilText_DrawTextRect(sWork_util_edit_addr->win, x, g.area.y, g.area.w, g.area.h, 2, 0x480, &g);
    }
    DWCUtilText_RequestUpload(sWork_util_edit_addr->win);
}

#pragma thumb reset
