#include <nitro/types.h>
#include "w189/wchan.h"
#include "w189/cblist.h"

void MI_CpuFill8(void *dst, s32 v, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 n);

#pragma thumb on
BOOL WBT_RegisterBlock(WCtx_w189 *c, WEnt_w189 *e, u32 id, const void *info, u8 *data, u32 f4)
{
    u32 ie = OS_DisableInterrupts();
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
        MI_CpuFill8(e->info, 0, sizeof(e->info));
    } else {
        MI_CpuCopy8(info, e->info, sizeof(e->info));
    }
    e->data = data;
    e->f30 = 0;
    e->f32 = data == NULL ? 1 : 0;
    OS_RestoreInterrupts(ie);
    return TRUE;
}
#pragma thumb reset
