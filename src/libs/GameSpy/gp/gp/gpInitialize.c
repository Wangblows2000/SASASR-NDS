#include <nitro/types.h>

#pragma thumb on

extern int __GSIACResult;
int gpiInitialize(void *p, int a1, int a2, int a3);

int gpInitialize(void *p, int a1, int a2, int a3) {
    if (__GSIACResult != 1)
        return 2;
    if (p == 0)
        return 2;
    return gpiInitialize(p, a1, a2, a3);
}

#pragma thumb reset
