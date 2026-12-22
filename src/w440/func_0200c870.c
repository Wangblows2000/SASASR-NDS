#include <nitro/types.h>

typedef struct {
    fx32 x;
    fx32 y;
    fx32 z;
} Vec_0200c870;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0x20 - 0x18];
    s32 f20;
} Node_0200c870;

typedef struct {
    u8 pad0[4];
    Vec_0200c870 pos;
    u8 pad10[0x20 - 0x10];
    Vec_0200c870 *f20;
} Obj_0200c870;

typedef struct {
    u8 active;
    u8 pad1[3];
    s32 type;
    u8 pad8[4];
    Obj_0200c870 *c;
    Node_0200c870 *n;
} Item_0200c870;

typedef struct {
    u8 pad0[0xc];
    Obj_0200c870 *c;
    Node_0200c870 *n;
} Head_0200c870;

typedef struct {
    Head_0200c870 *head;
    fx32 f4;
    fx32 f8;
    fx32 fc;
    fx32 f10;
    s32 f14;
    u8 pad18[4];
    s32 count;
    u8 pad20[4];
    Item_0200c870 **items;
} Self_0200c870;

extern s16 data_020fe5b8[];
extern s32 data_02103a2c;

fx32 func_020ce1a4(fx32 a, fx32 b);
fx32 func_020cd8e8(fx32 a, fx32 b);

#define IDX_0200c870(deg) ((u16)(((u64)(s64)(deg) * 0xb60b60b60bULL + 0x80000000000ULL) >> 44))
#define FXC_0200c870(x) ((fx32)(((x) > 0) ? ((x) * 4096 + 0.5f) : ((x) * 4096 - 0.5f)))

static inline void Spin_0200c870(Item_0200c870 *it)
{
    Node_0200c870 *n = it->n;
    s32 a = n->f20;
    u8 *p = (u8 *)it->c;
    if (*(s32 *)(p + 0x908) != 0 || *(s32 *)(p + 0x95c) > 0 || *(s32 *)(p + 0x960) > 0 ||
        *(s32 *)(p + 0x964) > 0 || *(s32 *)(p + 0x954) > 0 || a != 0) {
        a = (u16)(a + 0x400);
    }
    n->f20 = a;
}

static inline void Set_0200c870(Node_0200c870 *n, fx32 x, fx32 y)
{
    n->f10 = x;
    n->f14 = y;
}

static inline fx32 Dot_0200c870(fx32 x, fx32 z, fx32 a, fx32 b)
{
    return func_020ce1a4(x, a) + func_020ce1a4(z, b);
}

static inline fx32 DotV_0200c870(Vec_0200c870 *v, fx32 a, fx32 b)
{
    return Dot_0200c870(v->x, v->z, a, b);
}

/* sin/cos come in as s16 (straight from the sine table) */
static inline void RotXZ_0200c870(fx32 x, fx32 z, s16 s, s16 c, fx32 *a, fx32 *b)
{
    *a = Dot_0200c870(x, z, c, s);
    *b = Dot_0200c870(x, z, -s, c);
}

static inline void Rot_0200c870(Self_0200c870 *self, Vec_0200c870 *v, fx32 *ox, fx32 *oy, s16 s, s16 c)
{
    fx32 a = DotV_0200c870(v, c, s);
    fx32 b = DotV_0200c870(v, -s, c);
    *ox = func_020cd8e8(a, self->f4) - self->fc;
    *oy = self->f10 + func_020cd8e8(b, self->f8);
}

static inline void Scr_0200c870(fx32 *x, fx32 *y, fx32 scale, fx32 tx, fx32 ty)
{
    *x = tx - *x;
    *y = ty - *y;
    *x = func_020ce1a4(scale, -*x);
    *y = func_020ce1a4(scale, -*y);
}

#pragma thumb on

void func_0200c870(Self_0200c870 *self, fx32 scale, fx32 tx, fx32 ty, BOOL flag)
{
    s32 i;
    fx32 x;
    fx32 z;
    fx32 m0;
    fx32 m2;
    u16 idx;
    fx32 px;
    fx32 py;
    fx32 nx;
    fx32 ny;
    Item_0200c870 *it;
    Node_0200c870 *n;

    for (i = 0; i < self->count; i++) {
        if (self->items[i]->active) {
            it = self->items[i];
            if (it->type == 6) {
                x = it->c->f20->x;
                z = it->c->f20->z;
            } else {
                x = it->c->pos.x;
                z = it->c->pos.z;
            }
            idx = IDX_0200c870(self->f14);
            RotXZ_0200c870(x, z, data_020fe5b8[(idx >> 4) * 2], data_020fe5b8[(idx >> 4) * 2 + 1], &m0, &m2);
            px = func_020cd8e8(m0, self->f4) - self->fc;
            py = self->f10 + func_020cd8e8(m2, self->f8);
            if (flag) {
                px -= 0x37000;
                py += 0xe000;
            } else {
                px += 0x2000;
                py -= 0x38000;
            }
            if (!flag) {
                Scr_0200c870(&px, &py, scale, tx, ty);
            }
            nx = px + 0x80000;
            ny = py + 0x120000;
            if (!flag) {
                ny += FXC_0200c870(data_02103a2c);
            }
            if (self->items[i]->type == 2) {
                Spin_0200c870(self->items[i]);
            }
            n = self->items[i]->n;
            n->f10 = nx;
            n->f14 = ny;
        }
    }
    if (self->head != NULL && self->head->n != NULL) {
        if (flag) {
            Obj_0200c870 *o = self->head->c;
            idx = IDX_0200c870(self->f14);
            Rot_0200c870(self, &o->pos, &px, &py, data_020fe5b8[(idx >> 4) * 2], data_020fe5b8[(idx >> 4) * 2 + 1]);
            Set_0200c870(self->head->n, px + 0x49000, py + 0x12e000);
        } else {
            Set_0200c870(self->head->n, 0x80000, 0x138000);
        }
        Spin_0200c870((Item_0200c870 *)self->head);
    }
}

#pragma thumb reset
