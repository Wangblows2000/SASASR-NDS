#include <nitro/types.h>

typedef struct {
    u32 attr01;
    u16 attr2;
    u16 affine;
} OamAttr_0207cc84;

typedef struct {
    void *win[3][4];
    OamAttr_0207cc84 *obj[0x2f];
    OamAttr_0207cc84 *obj2[4];
    void *spr[2];
    void *f104[4];
    void *f114;
    void *task;
    u8 f11c;
    u8 f11d;
    u8 f11e;
    u8 f11f;
    u8 f120;
    u8 f121;
    u8 f122;
    u8 f123;
    u8 f124;
    u8 f125[3];
} UnkStruct_0212027c;

extern UnkStruct_0212027c *data_0212027c;
extern const u8 data_020fd50d[];
extern const u8 data_020fd508[];
extern const u16 *data_0210d830[];

void *func_0208d638(u32 size, u32 align);
OamAttr_0207cc84 *func_0208cac0(int a, int b);
void *func_0208cadc(int a, int b, int c);
void func_0208c858(void *obj, int a, int b, int c);
void func_0208c9d8(void *obj, int a, int b);
void *func_0208ce9c(int a, int b, int c, int d, u32 *out, int e);
void func_0208d204(void *w, int x, int y, int wd, int ht, int pal, int font, u16 *text);
void *func_0208c6f4(int a, u32 b, int c);
void *func_0208e360(int a, void (*fn)(void *), int b, int prio);
void func_0207cf50(void *task);
void func_0207d77c(int a, int b, int y);

#pragma thumb on
void func_0207cc84(void)
{
    u16 rect[4] = {0};
    u32 tmp;
    u16 text[2];
    int i;
    int j;
    int idx;
    void *w;
    int k;

    rect[2] = 0x11;
    rect[3] = 0x12;
    data_0212027c = func_0208d638(sizeof(UnkStruct_0212027c), 4);
    data_0212027c->f11c = 0xff;
    data_0212027c->f121 = 0;
    data_0212027c->f123 = 1;
    data_0212027c->f124 = 1;
    for (i = 0; i < 0x2f; i++) {
        data_0212027c->obj[i] = func_0208cac0(0, 0x34);
        data_0212027c->obj[i]->attr01 = (data_0212027c->obj[i]->attr01 & 0xc1fffcff) | 0x200;
        data_0212027c->obj[i]->attr2 = (data_0212027c->obj[i]->attr2 & ~0xc00) | 0xc00;
    }
    for (i = 0; i < 4; i++) {
        data_0212027c->obj2[i] = func_0208cac0(0, data_020fd50d[i]);
        data_0212027c->obj2[i]->attr01 = (data_0212027c->obj2[i]->attr01 & 0xc1fffcff) | 0x200;
        data_0212027c->obj2[i]->attr2 = (data_0212027c->obj2[i]->attr2 & ~0xc00) | 0xc00;
    }
    for (i = 0; i < 2; i++) {
        data_0212027c->spr[i] = func_0208cadc(0, data_020fd508[i], 1);
        func_0208c858(data_0212027c->spr[i], -1, 0x200, 0);
        func_0208c9d8(data_0212027c->spr[i], -1, 3);
    }
    text[1] = 0;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            w = func_0208ce9c(0, 0x1c, 2, 0, &tmp, 0);
            k = 0;
            data_0212027c->win[i][j] = w;
            idx = j * 12;
            rect[0] = 0;
            for (; k < 12; k++, idx++) {
                text[0] = data_0210d830[i][idx];
                func_0208d204(data_0212027c->win[i][j], rect[0], rect[1], rect[2], rect[3], 2, 0x480, text);
                rect[0] += 0x12;
            }
            if (i == 0) {
                data_0212027c->f104[j] = func_0208c6f4(0, tmp, 1);
            }
        }
    }
    data_0212027c->f114 = func_0208cadc(0, 0x40, 1);
    func_0208c858(data_0212027c->f114, -1, 0x200, 0);
    func_0208c9d8(data_0212027c->f114, -1, 2);
    data_0212027c->task = func_0208e360(0, func_0207cf50, 0, 0x78);
    func_0207d77c(data_0212027c->f11d, 0, 0xc0);
}
#pragma thumb reset
