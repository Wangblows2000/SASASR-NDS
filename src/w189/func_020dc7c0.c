#include <nitro/types.h>
#include "w189/wchan.h"

void func_020d5174(void *dst, s32 v, u32 n);
void func_020dc818(WCtx_w189 *c, void *cb);

#pragma thumb on
void func_020dc7c0(WCtx_w189 *c, void *arg, void (*cb)(void *arg, WMsg_w189 *m))
{
    c->arg = arg;
    c->cb = cb;
    c->f300 = -1;
    c->f304 = -1;
    c->f308 = -1;
    c->req = NULL;
    c->free = NULL;
    c->seq = 0;
    c->f2fc = -1;
    c->f30c = 0;
    func_020d5174(&c->notify, 0, sizeof(c->notify));
    func_020d5174(c->ch, 0, sizeof(c->ch));
    func_020dc818(c, cb);
}
#pragma thumb reset
