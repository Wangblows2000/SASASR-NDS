#include <nitro/types.h>
#include "w189/wchan.h"
#include "w189/cblist.h"

void WBTi_StartCommand(WCtx_w189 *c);

#pragma thumb on
void WBT_PostCommand(WCtx_w189 *c, WReq_w189 *r, u16 mask, void (*cb)(void *arg, WMsg_w189 *m))
{
    u32 e = OS_DisableInterrupts();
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
            WBTi_StartCommand(c);
        }
    }
    OS_RestoreInterrupts(e);
}
#pragma thumb reset
