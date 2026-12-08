#include <nitro/types.h>
#include <w44/sndplayer.h>

#pragma thumb on

void func_020c6b38(W44Player *p) {
    W44Player *n;
    for (n = (W44Player *)func_020c02f0(data_021263bc, NULL); n != NULL; n = (W44Player *)func_020c02f0(data_021263bc, n)) {
        if (p->prio < n->prio) {
            break;
        }
    }
    func_020c027c(data_021263bc, n, p);
}

#pragma thumb reset
