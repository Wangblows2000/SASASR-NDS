#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

void func_020ba964(W41Pcb *c);

void func_020ba8fc(W41Pcb *c) {
    s32 i;
again:
    if (c->seg[0].start != 0 && c->got >= c->seg[0].start) {
        c->rcvnxt += c->seg[0].start + c->seg[0].len - c->got;
        c->got = c->seg[0].start + c->seg[0].len;
        c->seg[0].start = 0;
        func_020ba964(c);
    }
    for (i = 0; i < 3; i++) {
        if (c->seg[i].start != 0 && c->seg[i + 1].start != 0 &&
            c->seg[i].start + c->seg[i].len >= c->seg[i + 1].start) {
            c->seg[i].len = c->seg[i + 1].start + c->seg[i + 1].len - c->seg[i].start;
            c->seg[i + 1].start = 0;
            func_020ba964(c);
            goto again;
        }
    }
}

#pragma thumb reset
