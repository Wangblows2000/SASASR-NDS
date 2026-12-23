#include <nitro/types.h>
#include <w44/sndplayer.h>

#pragma thumb on

void ShutdownPlayer_player(W44Player *p) {
    W44HeapList *h;
    if (p->handle != NULL) {
        *p->handle = NULL;
        p->handle = NULL;
    }
    h = p->list;
    NNS_FndRemoveListObject(h, p);
    p->list = NULL;
    if (p->node != NULL) {
        NNS_FndAppendListObject(h->list1, p->node);
        p->node->player = NULL;
        p->node = NULL;
    }
    NNS_FndRemoveListObject(sPrioList, p);
    NNS_FndAppendListObject(sFreeList, p);
    p->active = 0;
}

#pragma thumb reset
