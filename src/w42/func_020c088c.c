#include <nitro/types.h>

void *func_020c07bc(void *f, u32 size, s32 align);
void *func_020c07fc(void *f, u32 size, s32 align);

#pragma thumb on
void *func_020c088c(void *heap, u32 size, s32 align) {
    void *f = (u8 *)heap + 0x24;
    if (size == 0)
        size = 1;
    size = (size + 3) & ~3;
    if (align >= 0)
        return func_020c07bc(f, size, align);
    return func_020c07fc(f, size, -align);
}
#pragma thumb reset
