#include <nitro/types.h>

#pragma thumb on
#pragma opt_propagation off
#pragma opt_dead_assignments off

typedef struct {
    u16 next;
    u16 size;
} UnkBlk_0203f3fc;

typedef struct {
    u16 f0;
    u16 shift;
    u16 head;
    u16 end;
    u32 f8;
    u32 used;
    UnkBlk_0203f3fc tab[1];
} UnkStruct_0203f3fc;

void ObjVramHeap_Free(UnkStruct_0203f3fc *p, u32 addr)
{
    u32 e;
    u16 size;
    u32 idx;
    s32 next;
    s32 cur;

    if (addr == 0x1000000) {
        return;
    }
    idx = (u16)(addr >> p->shift);
    size = p->tab[idx].size;
    for (cur = p->head; cur != p->end; cur = next) {
        if (cur > idx) {
            if (p->head == idx + size) {
                p->tab[idx].size = size + p->tab[p->head].size;
                p->tab[idx].next = p->tab[p->head].next;
            } else {
                p->tab[idx].next = p->head;
            }
            p->head = idx;
            break;
        }
        next = p->tab[cur].next;
        if (next > idx) {
            UnkBlk_0203f3fc *tab = p->tab; /* unused, but its address is computed in the original */
            e = idx + size;
            if (next == e) {
                p->tab[idx].next = p->tab[idx + size].next;
                p->tab[idx].size += p->tab[idx + size].size;
                p->tab[cur].next = idx;
                if (cur + p->tab[cur].size == idx) {
                    p->tab[cur].size += p->tab[idx].size;
                    p->tab[cur].next = p->tab[idx].next;
                }
            } else if (cur + p->tab[cur].size == idx) {
                p->tab[cur].size += size;
            } else {
                p->tab[idx].next = next;
                p->tab[cur].next = idx;
            }
            break;
        }
    }
    p->used -= size << p->shift;
}

#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma thumb reset
