#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

void sack_insert_block(W41Pcb *c, s32 idx) {
    s32 i;
    for (i = 2; i >= idx; i--) {
        c->seg[i + 1] = c->seg[i];
    }
    c->seg[idx].start = 0;
}

#pragma thumb reset
