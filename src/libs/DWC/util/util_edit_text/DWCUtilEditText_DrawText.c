#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} UnkRect_02082fd4;

typedef struct {
    u16 ch;
    u16 f2;
    UnkRect_02082fd4 rect;
} UnkGlyph_02082fd4;

typedef struct {
    void *win;      /* 0x00 */
    void *oam;      /* 0x04 */
    u8 text[0x20];  /* 0x08 */
} UnkObj_02120300;

extern UnkObj_02120300 *sWork_util_edit_text;
extern u8 kColumnX_util_edit_text[];
void DWCUtilText_Clear(void *w, s32 a);
void DWCUtilText_DrawTextRect(void *w, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, UnkGlyph_02082fd4 *g);
void DWCUtilText_RequestUpload(void *w);

void DWCUtilEditText_DrawText(void) {
    UnkGlyph_02082fd4 g;
    s32 i;
    s32 j;
    UnkRect_02082fd4 *r;
    r = &g.rect;
    r->x = 0;
    r->y = 0;
    r->w = 0;
    r->h = 0;
    g.rect.y = 0x20;
    g.rect.w = 0xe;
    g.rect.h = 0x10;
    DWCUtilText_Clear(sWork_util_edit_text->win, 0);
    g.f2 = 0;
    for (i = 0, j = 0; i < 0x20; i++, j++) {
        if (i == 0x10) {
            g.rect.y = 0x31;
            j = 0;
        }
        if (sWork_util_edit_text->text[i] == 0x20) {
            g.ch = 0xe01d;
        } else {
            g.ch = sWork_util_edit_text->text[i];
        }
        g.rect.x = kColumnX_util_edit_text[j];
        DWCUtilText_DrawTextRect(sWork_util_edit_text->win, g.rect.x, g.rect.y, g.rect.w, g.rect.h, 2, 0x480, &g);
    }
    DWCUtilText_RequestUpload(sWork_util_edit_text->win);
}

#pragma thumb reset
