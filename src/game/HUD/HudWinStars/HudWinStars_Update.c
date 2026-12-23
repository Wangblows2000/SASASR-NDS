#include <nitro/types.h>
#include <w13/rand.h>

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    s32 f1c;
    s32 f20;
} Mdl_0200c084;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    Mdl_0200c084 *f20;
} Part_0200c084;

typedef struct {
    u8 pad0[7];
    u8 f7;
    u8 pad8[0x248 - 8];
    Part_0200c084 *parts[16];
    s32 n;
    s32 f28c;
    s32 f290;
    s32 f294;
    s32 f298;
    s32 f29c;
} Obj_0200c084;

typedef struct {
    u8 pad0[4];
    u8 f4[0x7e0 - 4];
    s32 f7e0;
} Arg_0200c084;

extern UnkRand_w13 gRandom;

BOOL HudWinStars_WorldToScreen(void *p, s32 *x, s32 *y);
void Sprite_SetCell(Mdl_0200c084 *m, s32 mode);

#pragma thumb on

static inline void SetScale_0200c084(Mdl_0200c084 *m, s32 sx, s32 sy)
{
    m->f18 = sx;
    m->f1c = sy;
    m->f20 = 0;
}

void HudWinStars_Update(Obj_0200c084 *o, Arg_0200c084 *a)
{
    s32 x;
    s32 y;
    s32 scale;
    s32 mode;
    s32 i;
    s32 k;
    s32 base;

    scale = 0x1000;
    mode = 0;

    if (o->f29c > 0) {
        o->f290 = o->f29c;
        o->f29c = mode;
        scale <<= 1;
        mode = 1;
    } else {
        if (o->f294 > 0) {
            o->f294 = o->f294 - 1;
            o->f290 = o->f298;
        }
        if (o->f290 == 0) {
            o->f28c = 0;
        }
        if (o->f28c > 0) {
            o->f28c--;
        }
        if (o->f28c > 0) {
            o->f290 = 0;
        }
    }
    if (o->f290 != 0) {
        if (o->f7 != 0) {
            base = a->f7e0 * 14 + 0x3a;
            if (HudWinStars_WorldToScreen(a->f4, &x, &y) == 0) {
                for (i = 0; i < o->f290; i++) {
                    Part_0200c084 *p;
                    s32 k = o->n;
                    if (k == 16) {
                        break;
                    }
                    o->n++;
                    p = o->parts[k];
                    p->f0 = 0x300;
                    p->f4 = Rand32_w13(&gRandom, 0x1000) + 0x400;
                    p->fc = x << 12;
                    p->f10 = y << 12;
                    p->f14 = (base + Rand32_w13(&gRandom, 0x40) - 0x20) << 12;
                    p->f18 = Rand32_w13(&gRandom, 0x10000) - 0x8000;
                    p->f1c = Rand32_w13(&gRandom, 0x10) + 0x10;
                    p->f8 = 0;
                    {
                        Mdl_0200c084 *m = p->f20;
                        SetScale_0200c084(m, scale, scale);
                        Sprite_SetCell(m, mode);
                    }
                }
            }
        }
        o->f290 = 0;
        o->f28c = 2;
    }
    for (k = 0; k < o->n;) {
        Part_0200c084 *p = o->parts[k];
        if (p->f8 != 0) {
            p->f20->f20 = (u16)(p->f20->f20 + p->f8);
        }
        p->f0 += p->f4;
        if (p->f0 >= 0x8000) {
            s32 j;
            for (j = k; j + 1 < o->n; j++) {
                o->parts[j] = o->parts[j + 1];
            }
            o->n--;
            o->parts[o->n] = p;
        } else {
            k++;
        }
    }
}

#pragma thumb reset
