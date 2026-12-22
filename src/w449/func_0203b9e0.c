#include <nitro/types.h>
#include <w1/handle.h>
#include <w13/rand.h>

typedef struct {
    s16 x, y, z;
} SVec_0203b9e0;

typedef struct {
    const void *vtbl;           /* 0x000 */
    u8 f4;                      /* 0x004 */
    u8 pad5[3];
    s32 f8;                     /* 0x008 */
    s16 fc;                     /* 0x00c */
    u8 fe;                      /* 0x00e */
    u8 ff;                      /* 0x00f */
    u8 pad10[0x20 - 0x10];
    void *res;                  /* 0x020 */
    SVec_0203b9e0 vec[64];      /* 0x024 */
    s32 f1a4;                   /* 0x1a4 */
    s32 f1a8;                   /* 0x1a8 */
    s32 f1ac;                   /* 0x1ac */
    s32 f1b0;                   /* 0x1b0 */
    u8 pad1b4[0x1d4 - 0x1b4];
    s32 f1d4;                   /* 0x1d4 */
    u8 f1d8;                    /* 0x1d8 */
} UnkStruct_0203b9e0;

typedef struct {
    u8 pad0[0x18];
    s32 type;
    u8 pad1c[0x28 - 0x1c];
} Ent_0203b9e0;

typedef struct {
    s32 cur;
    u8 pad4[8];
    Ent_0203b9e0 *tab;
} Cur_0203b9e0;

extern u8 data_02107e88[];
extern Cur_0203b9e0 *data_027e0094;
extern char data_02107ea0[];
extern char data_02107ea8[];
extern char data_02107eb4[];
extern UnkRand_w13 data_02115134;

u32 func_0203b000(UnkStruct_Handle4 *h, const char *s);
void *func_0203a4d0(UnkStruct_Handle4 a, const char *b, u32 c, u32 d, u32 e);
void func_0203a720(void *p);

#pragma thumb on

static inline void SetU(u32 *out, u32 v)
{
    *out = v;
}

static inline u32 Rand(UnkRand_w13 *c, u32 max)
{
    c->x = c->mul * c->x + c->add;
    return (u32)(((c->x >> 32) * max) >> 32);
}

UnkStruct_0203b9e0 *func_0203b9e0(UnkStruct_0203b9e0 *p)
{
    s32 i;

    p->f4 = 1;
    p->ff = 1;
    p->f8 = -1;
    p->fc = -1;
    p->fe = 0;
    p->vtbl = data_02107e88;
    p->f1a4 = 0;
    p->f1a8 = 0;
    p->f1ac = 0;
    if (data_027e0094->tab[data_027e0094->cur].type == 7) {
        UnkStruct_Handle4 h;
        s32 none;
        SetU((u32 *)&none, -1);
        h.v = func_0203b000(&h, data_02107ea0);
        p->res = func_0203a4d0(h, data_02107ea8, 6, 0, none);
        p->f1d8 = 1;
    } else {
        UnkStruct_Handle4 h;
        s32 none;
        SetU((u32 *)&none, -1);
        h.v = func_0203b000(&h, data_02107ea0);
        p->res = func_0203a4d0(h, data_02107eb4, 6, 0, none);
        p->f1d8 = 0;
    }
    func_0203a720(p->res);
    for (i = 0; i < 64; i++) {
        p->vec[i].x = Rand(&data_02115134, 0x2000) - 0x1000;
        p->vec[i].y = Rand(&data_02115134, 0x2000) - 0x1000;
        p->vec[i].z = Rand(&data_02115134, 0x2000) - 0x1000;
    }
    p->f1d4 = 0;
    p->f1b0 = 0;
    return p;
}

#pragma thumb reset
