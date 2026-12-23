#include <nitro/types.h>
#include <w44/sndplayer.h>

#pragma thumb on

void InsertPrioList(W44Player *p) {
    W44Player *n;
    for (n = (W44Player *)NNS_FndGetNextListObject(sPrioList, NULL); n != NULL; n = (W44Player *)NNS_FndGetNextListObject(sPrioList, n)) {
        if (p->prio < n->prio) {
            break;
        }
    }
    NNS_FndInsertListObject(sPrioList, n, p);
}

#pragma thumb reset
