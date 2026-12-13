#include <nitro/types.h>

u64 func_02074f18(void *o, u32 a, u32 b);

#pragma thumb on
u64 func_02075388(u8 *o) {
    u64 r = 0;
    if (*(u32 *)(o + 0x1c) != 0) {
        r = func_02074f18(*(void **)(o + 0x1c), *(u32 *)(o + 0x24), 1);
    }
    return r;
}
#pragma thumb reset
