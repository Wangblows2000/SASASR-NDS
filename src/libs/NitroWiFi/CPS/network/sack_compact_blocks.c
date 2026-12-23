#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

void sack_compact_blocks(W41Pcb *c) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (c->seg[i].start == 0) {
            c->seg[i] = c->seg[i + 1];
            c->seg[i + 1].start = 0;
        }
    }
}

#pragma thumb reset
