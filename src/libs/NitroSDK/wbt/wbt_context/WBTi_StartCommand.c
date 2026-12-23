#include <nitro/types.h>
#include "w189/wchan.h"

void WBTi_InitRecvToken(void *a, BlkPool_w189 *p, u32 total, u32 *bits, u8 *base, s32 blk);

#pragma thumb on
void WBTi_StartCommand(WCtx_w189 *c)
{
    WMsg_w189 *m = c->req != NULL ? &c->req->msg : NULL;
    s32 i;
    BlkPool_w189 *p;
    u8 s;
    if (m != NULL) {
        c->seq++;
        s = *(volatile u8 *)&c->seq;
        if (s == 0) {
            c->seq = s + 1;
        }
        m->seq = c->seq;
        switch (m->type) {
        case 4:
        case 6:
            for (i = 0; i < 16; i++) {
                if (m->mask & (1 << i)) {
                    p = &c->ch[i].pool;
                    WBTi_InitRecvToken(c, p, m->total, m->bits[i], m->base[i], c->blk);
                    p->last = 0;
                }
            }
            break;
        case 2:
        case 10:
            break;
        default:
            m->type = 0;
            break;
        }
    }
}
#pragma thumb reset
