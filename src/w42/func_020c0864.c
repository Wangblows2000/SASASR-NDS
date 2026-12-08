#include <nitro/types.h>

void *func_020c0790(void *start, u32 end, u16 opt);

#pragma thumb on
void *func_020c0864(void *start, u32 size, u16 opt) {
    u32 end = (size + (u32)start) & ~3;
    start = (void *)(((u32)start + 3) & ~3);
    if ((u32)start > end || end - (u32)start < 0x30)
        return NULL;
    return func_020c0790(start, end, opt);
}
#pragma thumb reset
