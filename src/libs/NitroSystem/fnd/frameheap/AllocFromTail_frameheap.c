#include <nitro/types.h>
#include "w42/fndlist.h"

typedef struct {
    u32 head;
    u32 tail;
} UnkFrm_020c07fc;

void MIi_CpuClear32(u32 val, void *dst, u32 n);

#pragma thumb on
void *AllocFromTail_frameheap(UnkFrm_020c07fc *f, u32 size, s32 align) {
    u32 mem = (f->tail - size) & ~(align - 1);
    u16 opt;
    u32 n;
    if (mem < f->head)
        return NULL;
    n = f->tail - mem;
    opt = ((W42HeapHead *)((u8 *)f - sizeof(W42HeapHead)))->attr.bits.opt;
    if (opt & 1)
        MIi_CpuClear32(0, (void *)mem, n);
    f->tail = mem;
    return (void *)mem;
}
#pragma thumb reset
