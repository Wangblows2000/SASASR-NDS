#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

void sack_mark_newest(W41Pcb *c, s32 idx) {
    s32 i;
    u32 max = 0;
    for (i = 0; i < 3 && c->seg[i].start != 0; i++) {
        if (max < c->seg[i].age) max = c->seg[i].age;
    }
    c->seg[idx].age = max + 1;
}

#pragma thumb reset
