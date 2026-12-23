#include <nitro/types.h>
#include "base.h"

typedef struct DWCUtilArea DWCUtilArea;
typedef struct DWCUtilGlyph DWCUtilGlyph;
typedef struct UnkObj_02120300_DWCUtilEditText_DrawText UnkObj_02120300_DWCUtilEditText_DrawText;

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

struct UnkObj_02120300_DWCUtilEditText_DrawText {
    void *win;      /* 0x00 */
    void *oam;      /* 0x04 */
    u8 text[0x20];  /* 0x08 */
};

#pragma thumb on

extern UnkObj_02120300_DWCUtilEditText_DrawText *sWork_util_edit_text;
extern u8 kColumnX_util_edit_text[];
void DWCUtilText_Clear(void *w, s32 a);
void DWCUtilText_DrawTextRect(void *w, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, DWCUtilGlyph *g);
void DWCUtilText_RequestUpload(void *w);

void DWCUtilEditText_DrawText(void) {
    DWCUtilGlyph g;
    s32 i;
    s32 j;
    DWCUtilArea *r;
    r = &g.area;
    r->x = 0;
    r->y = 0;
    r->w = 0;
    r->h = 0;
    g.area.y = 0x20;
    g.area.w = 0xe;
    g.area.h = 0x10;
    DWCUtilText_Clear(sWork_util_edit_text->win, 0);
    g.terminator = 0;
    for (i = 0, j = 0; i < 0x20; i++, j++) {
        if (i == 0x10) {
            g.area.y = 0x31;
            j = 0;
        }
        if (sWork_util_edit_text->text[i] == 0x20) {
            g.ch = 0xe01d;
        } else {
            g.ch = sWork_util_edit_text->text[i];
        }
        g.area.x = kColumnX_util_edit_text[j];
        DWCUtilText_DrawTextRect(sWork_util_edit_text->win, g.area.x, g.area.y, g.area.w, g.area.h, 2, 0x480, &g);
    }
    DWCUtilText_RequestUpload(sWork_util_edit_text->win);
}

#pragma thumb reset
