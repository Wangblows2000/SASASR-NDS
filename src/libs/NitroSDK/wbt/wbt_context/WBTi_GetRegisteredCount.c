#include <nitro/types.h>
#include "w189/wchan.h"
#include "w189/cblist.h"

#pragma thumb on
s32 WBTi_GetRegisteredCount(WCtx_w189 *c)
{
    s32 n = 0;
    u32 ie = OS_DisableInterrupts();
    WEnt_w189 *p;
    for (p = c->head; p != NULL; p = p->next) {
        n++;
    }
    OS_RestoreInterrupts(ie);
    return n;
}
#pragma thumb reset
