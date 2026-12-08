#include <nitro/types.h>
#include <w44/sndplayer.h>

#pragma thumb on

void func_020c6bf4(W44Player *p) {
    W44HeapList *h;
    if (p->handle != NULL) {
        *p->handle = NULL;
        p->handle = NULL;
    }
    h = p->list;
    func_020c02b4(h, p);
    p->list = NULL;
    if (p->node != NULL) {
        func_020c0224(h->list1, p->node);
        p->node->player = NULL;
        p->node = NULL;
    }
    func_020c02b4(data_021263bc, p);
    func_020c0224(data_021263b0, p);
    p->active = 0;
}

#pragma thumb reset
