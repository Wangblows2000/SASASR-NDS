#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 x;
    u16 y;
    u16 w;
} UnkPos_020837dc;

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} UnkRect_020837dc;

typedef struct {
    u16 ch;
    u16 f2;
    UnkRect_020837dc rect;
} UnkGlyph_020837dc;

typedef struct {
    void *win;      /* 0x00 */
    void *oam;      /* 0x04 */
    u8 text[0x20];  /* 0x08 */
} UnkObj_02120304;

extern UnkObj_02120304 *sWork_util_edit_addr;
extern UnkPos_020837dc kDigitPosition_util_edit_addr;
extern u8 kDigitX_util_edit_addr[];
void DWCUtilText_Clear(void *w, s32 a);
void DWCUtilText_DrawTextRect(void *w, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, UnkGlyph_020837dc *g);
void DWCUtilText_RequestUpload(void *w);

void DWCUtilEditAddr_DrawDigits(void) {
    UnkGlyph_020837dc g;
    s32 i;
    u8 x;
    *(UnkPos_020837dc *)&g.rect = kDigitPosition_util_edit_addr;
    *(volatile u16 *)&g.rect.w = 0xb;
    g.rect.h = 0x10;
    DWCUtilText_Clear(sWork_util_edit_addr->win, 0);
    g.f2 = 0;
    for (i = 0; i < 0xc; i++) {
        g.ch = sWork_util_edit_addr->text[i];
        x = kDigitX_util_edit_addr[i];
        g.rect.x = x;
        DWCUtilText_DrawTextRect(sWork_util_edit_addr->win, x, g.rect.y, g.rect.w, g.rect.h, 2, 0x480, &g);
    }
    DWCUtilText_RequestUpload(sWork_util_edit_addr->win);
}

#pragma thumb reset
