#include <nitro/types.h>
#include <w44/sndplayer.h>

#pragma thumb on

void func_020c6b00(W44HeapList *h, W44Player *p) {
    W44Player *n;
    for (n = (W44Player *)func_020c02f0(h, NULL); n != NULL; n = (W44Player *)func_020c02f0(h, n)) {
        if (p->prio < n->prio) {
            break;
        }
    }
    func_020c027c(h, n, p);
    p->list = h;
}

#pragma thumb reset
