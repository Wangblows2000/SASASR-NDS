#include <nitro/types.h>
#include "w42/fndlist.h"

#pragma thumb on
void NNS_FndRemoveListObject(W42List *l, void *obj) {
    W42Link *lk = W42_LINK(l, obj);
    if (lk->prev == NULL)
        l->head = lk->next;
    else
        W42_LINK(l, lk->prev)->next = lk->next;
    if (lk->next == NULL)
        l->tail = lk->prev;
    else
        W42_LINK(l, lk->next)->prev = lk->prev;
    lk->prev = NULL;
    lk->next = NULL;
    l->count--;
}
#pragma thumb reset
