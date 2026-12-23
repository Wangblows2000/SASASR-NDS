#include <nitro/types.h>
#include <w6/table.h>

#pragma thumb on

void RaceResults_ctor(UnkStruct_0201fc08 *p) {
    UnkSlot_0201f754 *s;
    UnkGroup_0201fc08 *g;
    UnkEntry_0201fc08 *e;
    u8 *b;
    s = p->slots.slot;
    do {
        s->id = (u32)-1;
        s->val = 0;
        s++;
    } while (s < p->slots.slot + 4);
    p->slots.enabled = 0;
    g = p->g;
    do {
        g->f0 = 0;
        e = g->e;
        g++;
        do {
            e->f0 = 0;
            e->f4 = 0;
            e->f8 = 0;
            e->fc = 0;
            e->f10 = 0;
            e->f1c = -1;
            b = e->f11;
            b[0] = 0;
            b[1] = 0;
            b[2] = 0;
            b[3] = 0;
            b[4] = 0;
            b[5] = 0;
            b[6] = 0;
            b[7] = 0;
            b[8] = 0;
            b[9] = 0;
            b[10] = 0;
            e++;
        } while (e < (UnkEntry_0201fc08 *)g);
    } while (g < p->g + 4);
    p->f334 = 0;
    p->f33c = 0;
    p->f340 = 0;
    p->f348 = 0;
    p->f34c = 0;
    p->f34d = 0;
    p->f34e = 0;
}

#pragma thumb reset
