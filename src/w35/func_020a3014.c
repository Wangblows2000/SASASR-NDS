#include <nitro/types.h>

#pragma thumb on

int func_020a3f4c(void *p, int a);

int func_020a3014(u8 **p) {
    if (p == 0 || *p == 0)
        return 2;
    if (*(u32 *)(*p + 0x108) != 0)
        return 0;
    return func_020a3f4c(p, 0);
}

#pragma thumb reset
