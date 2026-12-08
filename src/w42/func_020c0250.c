#include <nitro/types.h>
#include "w42/fndlist.h"

#pragma thumb on
void func_020c0250(W42List *l, void *obj) {
    W42Link *lk;
    if (l->head == NULL) {
        func_020c0208(l, obj);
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
