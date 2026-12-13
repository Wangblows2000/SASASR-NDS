#include <nitro/types.h>
#include "w189/wchan.h"
#include "w189/cblist.h"

void func_020d5174(void *dst, s32 v, u32 n);
void func_020d5208(const void *src, void *dst, u32 n);

#pragma thumb on
BOOL func_020dc9b8(WCtx_w189 *c, WEnt_w189 *e, u32 id, const void *info, u8 *data, u32 f4)
{
    u32 ie = func_020d83fc();
    WEnt_w189 **pp = &c->head;
    WEnt_w189 *p;
    for (p = *pp; p != NULL; p = p->next) {
        if (p->id == id) {
            return FALSE;
        }
        pp = &p->next;
    }
    *pp = e;
    e->next = NULL;
    e->id = id;
    e->f4 = f4;
    if (info == NULL) {
        func_020d5174(e->info, 0, sizeof(e->info));
    } else {
        func_020d5208(info, e->info, sizeof(e->info));
    }
    e->data = data;
    e->f30 = 0;
    e->f32 = data == NULL ? 1 : 0;
    func_020d8410(ie);
    return TRUE;
}
#pragma thumb reset
