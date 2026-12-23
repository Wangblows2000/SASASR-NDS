#include <nitro/types.h>
#include "w189/wchan.h"
#include "w189/cblist.h"

#pragma thumb on
WEnt_w189 *WBT_UnregisterBlock(WCtx_w189 *c, u32 id)
{
    WEnt_w189 *found = NULL;
    u32 ie = OS_DisableInterrupts();
    WEnt_w189 **pp = &c->head;
    WEnt_w189 *p;
    for (p = *pp; p != NULL; p = p->next) {
        if (p->id == id) {
            found = p;
            *pp = p->next;
            break;
        }
        pp = &p->next;
    }
    OS_RestoreInterrupts(ie);
    return found;
}
#pragma thumb reset
