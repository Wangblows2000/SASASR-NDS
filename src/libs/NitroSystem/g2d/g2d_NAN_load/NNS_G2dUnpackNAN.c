#include <nitro/types.h>

#pragma thumb on
#pragma opt_dead_assignments off
#pragma opt_loop_invariants off

typedef struct UnkStruct_020c10f8_E3 {
    u32 v;
    u32 w;
} UnkStruct_020c10f8_E3;

typedef struct UnkStruct_020c10f8_E1 {
    u16 n;
    u16 pad;
    u32 unk4;
    u32 unk8;
    UnkStruct_020c10f8_E3 *p;
} UnkStruct_020c10f8_E1;

typedef struct UnkStruct_020c10f8_E2 {
    u16 n;
    u16 pad;
    u32 a;
    u32 *b;
} UnkStruct_020c10f8_E2;

typedef struct UnkStruct_020c10f8_Q {
    u16 n;
    u16 pad;
    UnkStruct_020c10f8_E2 *tab;
} UnkStruct_020c10f8_Q;

typedef struct UnkStruct_020c10f8 {
    u16 n;
    u16 pad;
    UnkStruct_020c10f8_E1 *tab;
    u32 b8;
    u8 *bc;
    u32 unk10;
    u32 b14;
} UnkStruct_020c10f8;

/* offset -> address: returns the field value rebased onto base */
static inline u32 Rebase(const u32 *f, u32 base) {
    return base + *f;
}

void NNS_G2dUnpackNAN(UnkStruct_020c10f8 *h) {
    UnkStruct_020c10f8_E1 *tab;
    u32 b8;
    u16 i;
    u16 j;
    u8 *bc;

    tab = (UnkStruct_020c10f8_E1 *)((u32)h->tab + (u32)h);
    h->tab = tab;
    b8 = h->b8 + (u32)h;
    h->b8 = b8;
    bc = (u8 *)(h->bc + (u32)h);
    h->bc = bc;
    for (i = 0; i < h->n; i++) {
        tab[i].p = (UnkStruct_020c10f8_E3 *)(b8 + (u32)tab[i].p);
        for (j = 0; j < tab[i].n; j++) {
            tab[i].p[j].v = Rebase(&tab[i].p[j].v, (u32)bc);
        }
    }
    if (h->b14 != 0) {
        UnkStruct_020c10f8_Q *q;
        u8 *p;
        u32 k;
        u32 m;
        UnkStruct_020c10f8_E2 *e;
        p = (u8 *)(h->b14 + (u32)h);
        q = (UnkStruct_020c10f8_Q *)(p + 8);
        h->b14 = (u32)p;
        q->tab = (UnkStruct_020c10f8_E2 *)((u32)q->tab + (u32)q);
        for (k = 0; k < q->n; k++) {
            e = &q->tab[k];
            e->a += (u32)q;
            e->b = (u32 *)((u32)e->b + (u32)q);
            for (m = 0; m < e->n; m++) {
                e->b[m] += (u32)q;
            }
        }
    }
}

#pragma thumb reset
