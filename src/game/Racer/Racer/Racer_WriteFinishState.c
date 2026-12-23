#include <nitro/types.h>

typedef struct {
    s32 a, b, c, d, e;
    s32 f, g;
    s32 arr[12];
} UnkCfg_0202cdf0;

typedef struct { s32 hdr; s32 v[12]; } Tab_0202cdf0;

typedef struct {
    u8 pad0[0x7b4];
    Tab_0202cdf0 t7b4;
    u8 pad7e8[0xaa0 - 0x7e8];
    s32 faa0;
    u8 padaa4[4];
    s32 faa8;
    u8 padaac[0xab8 - 0xaac];
    s32 fab8;
    s32 fabc;
    s32 fac0;
    u8 padac4[0xacd - 0xac4];
    u8 facd;
    u8 face;
} UnkStruct_0202cdf0;

#pragma thumb on
void Racer_WriteFinishState(UnkStruct_0202cdf0 *o, UnkCfg_0202cdf0 *c)
{
    s32 i;
    Tab_0202cdf0 *t;
    c->a = o->faa8;
    c->b = o->faa0;
    c->c = o->fab8;
    c->d = o->fabc;
    c->e = o->fac0;
    c->f = o->face;
    c->g = o->facd;
    t = &o->t7b4;
    for (i = 0; i < 12; i++) {
        c->arr[i] = t->v[i];
    }
}
#pragma thumb reset
