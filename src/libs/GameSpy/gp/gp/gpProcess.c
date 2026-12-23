#include <nitro/types.h>

#pragma thumb on

int gpiProcess(void *p, int a);

int gpProcess(u8 **p) {
    if (p == 0 || *p == 0)
        return 2;
    if (*(u32 *)(*p + 0x108) != 0)
        return 0;
    return gpiProcess(p, 0);
}

#pragma thumb reset
