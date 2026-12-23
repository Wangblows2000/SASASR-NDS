#include <nitro/types.h>
#include "w189/wchan.h"

#pragma thumb on
void WBT_ResetContext(WCtx_w189 *c, void (*cb)(void *arg, WMsg_w189 *m))
{
    WReq_w189 *r;
    s32 i;
    c->f2ec = -1;
    c->blk = 0;
    c->stride = 0;
    c->head = NULL;
    c->cb = cb;
    while ((r = c->req) != NULL) {
        c->req = r->next;
        r->msg.type = 0;
    }
    c->notify.type = 0;
    c->notify.mask = 0;
    c->notify.bit = 0;
    for (i = 0; i < 16; i++) {
        c->ch[i].ack = 0;
    }
}
#pragma thumb reset
