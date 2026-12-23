#include <nitro/types.h>

#pragma thumb on

void *gsimalloc(u32 size);

typedef struct { u32 a; u32 b; } Pair_020a5dac;

typedef struct {
    u32 a;
    u32 b;
    void *o;
    s32 type;
} Ctx_020a5dac;

int gpiAddCallback(void *p, Pair_020a5dac h, void *ctx, void *it, s32 type);

void gpiCallErrorCallback(u8 **p, u32 a, s32 type) {
    u8 *o = *p;
    Pair_020a5dac h;
    Ctx_020a5dac *c;
    if (type == 1)
        *(u32 *)(o + 0x5bc) = 1;
    h = *(Pair_020a5dac *)(o + 0x1a8);
    if (h.a != 0) {
        c = gsimalloc(0x10);
        if (c != 0) {
            c->a = a;
            c->type = type;
            c->b = *(u32 *)(o + 0x5b8);
            c->o = o;
        }
        gpiAddCallback(p, h, c, 0, 1);
    }
}

#pragma thumb reset
