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

extern UnkObj_02120300 *data_02120300;
extern u8 data_020fda1e[];
void func_0208d278(void *w, s32 a);
void func_0208d204(void *w, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, UnkGlyph_02082fd4 *g);
void func_0208d2e4(void *w);

void func_02082fd4(void) {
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
    func_0208d278(data_02120300->win, 0);
    g.f2 = 0;
    for (i = 0, j = 0; i < 0x20; i++, j++) {
        if (i == 0x10) {
            g.rect.y = 0x31;
            j = 0;
        }
        if (data_02120300->text[i] == 0x20) {
            g.ch = 0xe01d;
        } else {
            g.ch = data_02120300->text[i];
        }
        g.rect.x = data_020fda1e[j];
        func_0208d204(data_02120300->win, g.rect.x, g.rect.y, g.rect.w, g.rect.h, 2, 0x480, &g);
    }
    func_0208d2e4(data_02120300->win);
}

#pragma thumb reset
