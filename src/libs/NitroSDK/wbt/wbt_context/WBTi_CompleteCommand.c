#include <nitro/types.h>
#include "w189/wchan.h"

void WBTi_StartCommand(WCtx_w189 *c);

static inline void PushFree_w189(WCtx_w189 *c, WReq_w189 *p, s32 n)
{
    WReq_w189 *r = p;
    while (--n >= 0) {
        r->next = c->free;
        c->free = r;
        r++;
    }
}

#pragma thumb on
void WBTi_CompleteCommand(WCtx_w189 *c, s32 cmd, s32 ch)
{
    WReq_w189 *req = c->req;
    WMsg_w189 *m = req != NULL ? &req->msg : NULL;
    WChan_w189 *h = &c->ch[ch];
    u32 bit;
    if (m != NULL && m->seq == h->seq) {
        bit = 1 << ch;
        m->ack = h->seq;
        m->bit = bit;
        if (m->mask & bit) {
            m->mask &= (u16)~bit;
            m->cmd = cmd;
            m->val = 0;
            if (req->cb != NULL) {
                req->cb(c->arg, m);
            } else if (m->cb != NULL) {
                m->cb(m);
            }
        }
        if (m->mask == 0) {
            req = c->req;
            c->req = req->next;
            PushFree_w189(c, req, 1);
            WBTi_StartCommand(c);
        }
    }
}
#pragma thumb reset
