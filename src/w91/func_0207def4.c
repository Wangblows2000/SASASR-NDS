#include <nitro/types.h>

typedef struct {
    u32 attr01;
    u16 attr2;
    u16 affine;
} OamAttr_0207def4;

typedef struct {
    u16 v[3];
} UnkRect3_0207def4;

typedef struct {
    void *win[4];
    OamAttr_0207def4 *obj[10];
    OamAttr_0207def4 *obj2[2];
    void *spr[2];
    void *f48[4];
    void *f58;
    void *task;
    u8 f60;
    u8 f61;
    u8 f62;
    u8 f63;
    u8 f64;
    u8 f65;
    u8 f66;
    u8 f67;
    u8 f68;
    u8 f69[3];
} UnkStruct_02120280;

extern UnkStruct_02120280 *data_02120280;
extern const UnkRect3_0207def4 data_020fd8cc;
extern const u8 data_020fd7ca[];
extern const u8 data_020fd7cc[];
extern const u16 data_020fd802[];

void *func_0208d638(u32 size, u32 align);
OamAttr_0207def4 *func_0208cac0(int a, int b);
void *func_0208cadc(int a, int b, int c);
void func_0208c858(void *obj, int a, int b, int c);
void func_0208c9d8(void *obj, int a, int b);
void *func_0208ce9c(int a, int b, int c, int d, u32 *out, int e);
void func_0208d204(void *w, int x, int y, int wd, int ht, int pal, int font, u16 *text);
void *func_0208c6f4(int a, u32 b, int c);
void *func_0208e360(int a, void (*fn)(void *), int b, int prio);
void func_0207e164(void *task);
void func_0207e7a8(int a, int y);

#pragma thumb on
void func_0207def4(void)
{
    u16 rect[4];
    u32 tmp;
    u16 text[2];
    int i;
    int idx;
    int k;
    void *w;

    *(UnkRect3_0207def4 *)rect = data_020fd8cc;
    *(volatile u16 *)&rect[2] = 0x1c;
    rect[3] = 0x14;
    data_02120280 = func_0208d638(sizeof(UnkStruct_02120280), 4);
    data_02120280->f60 = 0x1f;
    data_02120280->f63 = 0;
    data_02120280->f66 = 1;
    data_02120280->f67 = 1;
    data_02120280->f68 = 1;
    for (i = 0; i < 10; i++) {
        data_02120280->obj[i] = func_0208cac0(0, 0x36);
        data_02120280->obj[i]->attr01 = (data_02120280->obj[i]->attr01 & 0xc1fffcff) | 0x200;
        data_02120280->obj[i]->attr2 = (data_02120280->obj[i]->attr2 & ~0xc00) | 0xc00;
    }
    for (i = 0; i < 2; i++) {
        data_02120280->obj2[i] = func_0208cac0(0, data_020fd7ca[i]);
        data_02120280->obj2[i]->attr01 = (data_02120280->obj2[i]->attr01 & 0xc1fffcff) | 0x200;
        data_02120280->obj2[i]->attr2 = (data_02120280->obj2[i]->attr2 & ~0xc00) | 0xc00;
    }
    for (i = 0; i < 2; i++) {
        data_02120280->spr[i] = func_0208cadc(0, data_020fd7cc[i], 1);
        func_0208c858(data_02120280->spr[i], -1, 0x200, 0);
        func_0208c9d8(data_02120280->spr[i], -1, 3);
    }
    text[1] = 0;
    for (i = 0; i < 4; i++) {
        w = func_0208ce9c(0, 0xc, 4, 0, &tmp, 0);
        k = 0;
        data_02120280->win[i] = w;
        rect[0] = 0;
        idx = i * 3;
        for (; k < 3; k++, idx++) {
            text[0] = data_020fd802[idx];
            func_0208d204(data_02120280->win[i], rect[0], rect[1], rect[2], rect[3], 2, 0x480, text);
            rect[0] += 0x20;
        }
        data_02120280->f48[i] = func_0208c6f4(0, tmp, 0);
    }
    data_02120280->f58 = func_0208cadc(0, 0x44, 1);
    func_0208c858(data_02120280->f58, -1, 0x200, 0);
    func_0208c9d8(data_02120280->f58, -1, 2);
    data_02120280->task = func_0208e360(0, func_0207e164, 0, 0x78);
    func_0207e7a8(0, 0xc0);
}
#pragma thumb reset
