#include <nitro/types.h>
#include <w44/sndplayer.h>

#pragma thumb on

void InsertPlayerList(W44HeapList *h, W44Player *p) {
    W44Player *n;
    for (n = (W44Player *)NNS_FndGetNextListObject(h, NULL); n != NULL; n = (W44Player *)NNS_FndGetNextListObject(h, n)) {
        if (p->prio < n->prio) {
            break;
        }
    }
    NNS_FndInsertListObject(h, n, p);
    p->list = h;
}

#pragma thumb reset
