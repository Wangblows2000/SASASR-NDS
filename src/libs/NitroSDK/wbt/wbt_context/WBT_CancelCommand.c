#include <nitro/types.h>
#include "w189/wchan.h"
#include "w189/cblist.h"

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
s32 WBT_CancelCommand(WCtx_w189 *c, s32 mask)
{
    u32 ie;
    s32 i;
    WReq_w189 *req;
    WMsg_w189 *m;
    u16 *pm;
    s32 bit;
    ie = OS_DisableInterrupts();
    req = c->req;
    m = req != NULL ? &req->msg : NULL;
    if (m != NULL) {
        mask &= m->mask;
        i = 0;
        pm = &m->mask;
        for (;; i++) {
            bit = 1 << i;
            if (bit > mask) {
                break;
            }
            if (!(bit & mask)) {
                mask &= ~bit;
            } else if (req->cb != NULL) {
                m->cmd = 0x10;
                *pm &= (u16)~bit;
                m->bit = bit;
                req->cb(c->arg, m);
            } else if (m->cb != NULL) {
                m->cmd = 0x10;
                *pm &= (u16)~bit;
                m->bit = bit;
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
    OS_RestoreInterrupts(ie);
    return mask;
}
#pragma thumb reset
