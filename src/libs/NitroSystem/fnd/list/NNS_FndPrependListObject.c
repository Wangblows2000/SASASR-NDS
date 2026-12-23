#include <nitro/types.h>
#include "w42/fndlist.h"

#pragma thumb on
void NNS_FndPrependListObject(W42List *l, void *obj) {
    W42Link *lk;
    if (l->head == NULL) {
        SetFirstObject(l, obj);
        return;
    }
    lk = W42_LINK(l, obj);
    lk->prev = NULL;
    lk->next = l->head;
    W42_LINK(l, l->head)->prev = obj;
    l->head = obj;
    l->count++;
}
#pragma thumb reset
