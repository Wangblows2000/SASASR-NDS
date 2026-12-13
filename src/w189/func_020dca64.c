#include <nitro/types.h>
#include "w189/wchan.h"
#include "w189/cblist.h"

#pragma thumb on
s32 func_020dca64(WCtx_w189 *c)
{
    s32 n = 0;
    u32 ie = func_020d83fc();
    WEnt_w189 *p;
    for (p = c->head; p != NULL; p = p->next) {
        n++;
    }
    func_020d8410(ie);
    return n;
}
#pragma thumb reset
