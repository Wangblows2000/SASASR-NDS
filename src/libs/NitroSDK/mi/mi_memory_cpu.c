#include <nitro/types.h>
#include "libs/NitroSDK/mi/mi_memory_cpu.h"
#include "libs/NitroSDK/mi/mi_memory.h"

s32 MI_CpuCompare(const void *a, const void *b, u32 size) {
    const u8 *p = a;
    const u8 *q = b;
    for (; size != 0; size--) {
        s32 d = *p++ - *q++;
        if (d != 0) {
            return d;
        }
    }
    return 0;
}

void MI_CpuCopy(const void *src, void *dst, u32 size) {
    MI_CpuCopy8(src, dst, size);
}

/* overlapping copy */
void MI_CpuMove(const void *src, void *dst, u32 size) {
    const u8 *s = src;
    u8 *d = dst;
    if (s >= d) {
        if (s != d) {
            MI_CpuCopy8(src, dst, size);
        }
        return;
    }
    s += size;
    d += size;
    if ((((u32)s ^ (u32)d) & 3) == 0) {
        while (size != 0 && ((u32)d & 3)) {
            *--d = *--s;
            size--;
        }
        while (size >= 4) {
            s -= 4;
            d -= 4;
            *(u32 *)d = *(const u32 *)s;
            size -= 4;
        }
    }
    while (size != 0) {
        *--d = *--s;
        size--;
    }
}

