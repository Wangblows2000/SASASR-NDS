#include <nitro/types.h>
#pragma thumb on
typedef struct {
    u8 pad[0x18];
    u16 f18;
    u16 a : 5;
    u16 b : 4;
    u16 c : 4;
    u16 d : 3;
    u8 pad1c[4];
} UnkEnt_02033a64;
typedef struct { s32 idx; s32 f4; } UnkIdx_02033a64;
typedef struct {
    UnkEnt_02033a64 *ents;
    s32 n;
    u8 pad8[8];
    UnkIdx_02033a64 *list;
    s32 m;
} UnkPath_02033a64;
typedef struct { u16 h0; u8 b2; u8 pad3; u16 h4; u8 pad6[2]; s32 f8; s32 fc; } UnkSrc_02033a64;
typedef struct {
    u8 pad[0x160];
    s32 f160;
    u8 pad164[4];
    UnkSrc_02033a64 *f168;
    u16 h16c;
    u8 b16e;
    u8 pad16f;
    u16 h170;
    u8 pad172[2];
    s32 f174;
    s32 f178;
    u8 pad17c[0x2658 - 0x17c];
    UnkPath_02033a64 *path;
} UnkObj_02033a64;
typedef struct { u8 pad[0x18]; s32 f18; s32 f1c; u8 pad20[8]; } UnkEnt94_02033a64;
typedef struct { s32 idx; u8 pad4[8]; UnkEnt94_02033a64 *tab; } UnkG94_02033a64;
extern void *gDisplay;
extern UnkG94_02033a64 *gTrackTable;
void Display_SetFog(void *, u8, u16, s32, s32);
void Display_SetClearColor(void *, u16);

void Track_FinishPath(UnkObj_02033a64 *o) {
    s32 i;
    s32 dval;
    s32 cval;
    BOOL on;
    {
        s32 i;
        for (i = 0; i < o->path->m; i++) {
            o->path->ents[o->path->list[i].idx].b |= (u16)8;
        }
    }
    dval = 0;
    cval = 0xf;
    on = FALSE;
    {
    s32 i;
    for (i = 0; i < o->path->n; i++) {
        UnkEnt_02033a64 *e = &o->path->ents[i];
        s32 t;
        if (e->b & 4) {
            if (!on) {
                on = TRUE;
            } else {
                on = FALSE;
            }
        }
        if (on) {
            e->b |= (u16)4;
        }
        e = &o->path->ents[i];
        t = e->d;
        if (t == 6) {
            dval = 0;
        } else if (t != 0) {
            dval = t;
        }
        e->d = dval;
        e = &o->path->ents[i];
        if (e->a == 0) {
            if (e->c != 0xf) {
                cval = e->c;
            }
            e->c = cval;
        }
    }
    }
    {
    s32 i;
    for (i = 0; i < o->path->n; i++) {
        UnkEnt_02033a64 *e = &o->path->ents[i];
        if (e->a == 0 && e->c == 0xf) {
            e->c = cval;
        }
    }
    }
    if (o->f160 != 0) {
        UnkSrc_02033a64 *s = o->f168;
        o->h16c = s->h0;
        o->b16e = s->b2;
        o->h170 = s->h4;
        o->f174 = s->f8;
        o->f178 = s->fc;
        Display_SetFog(gDisplay, o->b16e, o->h170, o->f174, o->f178);
        Display_SetClearColor(gDisplay, o->h16c);
    }
    {
        UnkG94_02033a64 *g = gTrackTable;
        UnkEnt94_02033a64 *e = &g->tab[g->idx];
        if (e->f18 == 2 && e->f1c == 0) {
            s32 i;
            for (i = 0x77; i < 0x7d; i++) {
                o->path->ents[i].f18 = 2000;
            }
        }
    }
}
#pragma thumb reset
