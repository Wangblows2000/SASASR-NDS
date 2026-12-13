#include <nitro/types.h>
#pragma thumb on
void func_020c831c(u8 **p) {
    if (*p != 0) {
        *(u32 *)(*(u8 *volatile *)p + 0x118) |= 4;
    }
}
#pragma thumb reset
