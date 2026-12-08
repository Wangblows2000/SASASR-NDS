#include <nitro/types.h>
#include "w42/fndlist.h"

#pragma thumb on
void func_020c027c(W42List *l, void *before, void *obj) {
    W42Link *lk;
    void *prev;
    W42Link *pl;
    if (before == NULL) {
        func_020c0224(l, obj);
        return;
    }
    if (before == l->head) {
        func_020c0250(l, obj);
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
