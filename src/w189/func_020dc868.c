#include <nitro/types.h>
#include "w189/wchan.h"
#include "w189/cblist.h"

void func_020dbc8c(WCtx_w189 *c);

#pragma thumb on
void func_020dc868(WCtx_w189 *c, WReq_w189 *r, u16 mask, void (*cb)(void *arg, WMsg_w189 *m))
{
    u32 e = func_020d83fc();
    WReq_w189 *t;
    if (r != NULL) {
        t = (WReq_w189 *)c;
        while (t->next != NULL) {
            t = t->next;
        }
        t->next = r;
        r->next = NULL;
        r->msg.mask = mask;
        r->cb = cb;
        if (c->req == r) {
            func_020dbc8c(c);
        }
    }
    func_020d8410(e);
}
#pragma thumb reset
