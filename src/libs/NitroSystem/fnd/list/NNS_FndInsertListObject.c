#include <nitro/types.h>
#include "w42/fndlist.h"

#pragma thumb on
void NNS_FndInsertListObject(W42List *l, void *before, void *obj) {
    W42Link *lk;
    void *prev;
    W42Link *pl;
    if (before == NULL) {
        NNS_FndAppendListObject(l, obj);
        return;
    }
    if (before == l->head) {
        NNS_FndPrependListObject(l, obj);
        return;
    }
    lk = W42_LINK(l, obj);
    prev = W42_LINK(l, before)->prev;
    pl = W42_LINK(l, prev);
    lk->prev = prev;
    lk->next = before;
    pl->next = obj;
    W42_LINK(l, before)->prev = obj;
    l->count++;
}
#pragma thumb reset
