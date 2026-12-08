#include <nitro/types.h>

void *func_020c058c(void *heap, u32 size, s32 align);
void *func_020c060c(void *heap, u32 size, s32 align);

#pragma thumb on
void *func_020c0738(void *heap, u32 size, s32 align) {
    if (size == 0)
        size = 1;
    size = (size + 3) & ~3;
    if (align >= 0)
        return func_020c058c(heap, size, align);
    return func_020c060c(heap, size, -align);
}
#pragma thumb reset
