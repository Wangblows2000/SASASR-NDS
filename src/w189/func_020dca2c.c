#include <nitro/types.h>
#include "w189/wchan.h"
#include "w189/cblist.h"

#pragma thumb on
WEnt_w189 *func_020dca2c(WCtx_w189 *c, u32 id)
{
    WEnt_w189 *found = NULL;
    u32 ie = func_020d83fc();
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
    func_020d8410(ie);
    return found;
}
#pragma thumb reset
