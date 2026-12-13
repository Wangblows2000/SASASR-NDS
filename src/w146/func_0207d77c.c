#include <nitro/types.h>

typedef struct {
    u32 attr01;
    u16 attr2;
    u16 affine;
} OamAttr_0207d77c;

typedef struct {
    void *win[3][4];
    OamAttr_0207d77c *obj[0x2f];
    OamAttr_0207d77c *obj2[4];
    void *spr[2];
    void *f104[4];
} UnkStruct_0212027c;

typedef struct {
    u16 x;
    u16 y;
} UnkPos_0207d77c;

typedef struct {
    u8 v[5];
} UnkCnt_0207d77c;

extern UnkStruct_0212027c *data_0212027c;
extern const UnkCnt_0207d77c data_020fd554;
extern const UnkCnt_0207d77c data_020fd55c;
extern const UnkCnt_0207d77c data_020fd54c;
extern UnkPos_0207d77c data_020fd564[];
extern UnkPos_0207d77c data_020fd52c[];
extern UnkPos_0207d77c data_020fd524[];

void func_0208d284(void *w, int x, int y, void *a, int b);
s32 func_020cda84(s32 a, s32 b);
void func_0208c858(void *obj, int a, int b, int c);
void func_0208c940(void *obj, int a, int x, int y);

static inline void SetObjPos_0207d77c(OamAttr_0207d77c *o, int x, int y)
{
    o->attr01 = (o->attr01 & 0xfe00ff00) | (u8)y | ((x & 0x1ff) << 16);
}

#pragma thumb on
void func_0207d77c(int page, int row, int y)
{
    UnkCnt_0207d77c n0 = data_020fd554;
    UnkCnt_0207d77c n1 = data_020fd55c;
    UnkCnt_0207d77c n2 = data_020fd54c;
    int idx;
    int i;
    int m;

    for (i = 0, idx = row * 12; i < ((u8 *)&n0)[row]; i++, idx++) {
        data_0212027c->obj[idx]->attr01 &= 0xc1fffcff;
        SetObjPos_0207d77c(data_0212027c->obj[idx], data_020fd564[idx].x, y);
    }
    if (row < 4) {
        func_0208d284(data_0212027c->win[page][row], data_020fd564[row * 12].x, y, data_0212027c->f104[row], 2);
    }
    m = func_020cda84(row + 3, 4);
    for (i = 0; i < ((u8 *)&n1)[row]; i++) {
        data_0212027c->obj2[m]->attr01 &= 0xc1fffcff;
        SetObjPos_0207d77c(data_0212027c->obj2[m], data_020fd52c[m].x, y);
    }
    for (i = 0; i < ((u8 *)&n2)[row]; i++) {
        func_0208c858(data_0212027c->spr[i], -1, 0, 0);
        func_0208c940(data_0212027c->spr[i], -1, data_020fd524[i].x, y);
    }
}
#pragma thumb reset
