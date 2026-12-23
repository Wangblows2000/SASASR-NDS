#include <nitro/types.h>
#include "w42/fndlist.h"

typedef struct {
    u32 head;
    u32 tail;
} UnkFrm_020c07bc;

void MIi_CpuClear32(u32 val, void *dst, u32 n);

#pragma thumb on
void *AllocFromHead_frameheap(UnkFrm_020c07bc *f, u32 size, s32 align) {
    u32 mem = ((align - 1) + f->head) & ~(align - 1);
    u32 end = size + mem;
    u16 opt;
    u32 n;
    if (end > f->tail)
        return NULL;
    opt = ((W42HeapHead *)((u8 *)f - sizeof(W42HeapHead)))->attr.bits.opt;
    n = end - f->head;
    if (opt & 1)
        MIi_CpuClear32(0, (void *)f->head, n);
    f->head = end;
    return (void *)mem;
}
#pragma thumb reset
