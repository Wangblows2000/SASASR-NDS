#include <nitro/types.h>
#include "w189/wchan.h"

#pragma thumb on
void WBTi_NotifyPeerEvent(WCtx_w189 *c, s32 type, s32 ch, u16 val)
{
    BOOL ok = TRUE;
    WChan_w189 *h = &c->ch[ch];
    WMsg_w189 *n;
    if (type != 0xd && h->seq == h->ack) {
        ok = FALSE;
    } else if (type == 8 && h->f4 < 1000) {
        ok = FALSE;
    }
    if (ok) {
        n = &c->notify;
        h->ack = h->seq;
        n->ack = h->seq;
        n->cmd = type;
        c->notify.type = 0xc;
        n->val = val;
        n->bit = 1 << ch;
        if (c->cb != NULL) {
            c->cb(c->arg, n);
        } else if (n->cb != NULL) {
            n->cb(n);
        }
    }
}
#pragma thumb reset
