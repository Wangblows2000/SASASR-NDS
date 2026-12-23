#include <nitro/types.h>
#include "w189/wchan.h"

void MI_CpuFill8(void *dst, s32 v, u32 n);
void WBT_ResetContext(WCtx_w189 *c, void *cb);

#pragma thumb on
void WBT_InitContext(WCtx_w189 *c, void *arg, void (*cb)(void *arg, WMsg_w189 *m))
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
    MI_CpuFill8(&c->notify, 0, sizeof(c->notify));
    MI_CpuFill8(c->ch, 0, sizeof(c->ch));
    WBT_ResetContext(c, cb);
}
#pragma thumb reset
