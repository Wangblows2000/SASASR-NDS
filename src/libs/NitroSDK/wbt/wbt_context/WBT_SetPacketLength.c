#include <nitro/types.h>
#include "w189/wchan.h"

#pragma thumb on
s32 WBT_SetPacketLength(WCtx_w189 *c, s32 a, s32 b)
{
    WMsg_w189 *m = c->req != NULL ? &c->req->msg : NULL;
    if (m == NULL || (m->type != 4 && m->type != 6)) {
        c->stride = a - 14;
        c->blk = b - 14;
    }
    return 0;
}
#pragma thumb reset
