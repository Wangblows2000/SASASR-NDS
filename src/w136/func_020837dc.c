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

extern UnkObj_02120304 *data_02120304;
extern UnkPos_020837dc data_020fda54;
extern u8 data_020fda40[];
void func_0208d278(void *w, s32 a);
void func_0208d204(void *w, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, UnkGlyph_020837dc *g);
void func_0208d2e4(void *w);

void func_020837dc(void) {
    UnkGlyph_020837dc g;
    s32 i;
    u8 x;
    *(UnkPos_020837dc *)&g.rect = data_020fda54;
    *(volatile u16 *)&g.rect.w = 0xb;
    g.rect.h = 0x10;
    func_0208d278(data_02120304->win, 0);
    g.f2 = 0;
    for (i = 0; i < 0xc; i++) {
        g.ch = data_02120304->text[i];
        x = data_020fda40[i];
        g.rect.x = x;
        func_0208d204(data_02120304->win, x, g.rect.y, g.rect.w, g.rect.h, 2, 0x480, &g);
    }
    func_0208d2e4(data_02120304->win);
}

#pragma thumb reset
