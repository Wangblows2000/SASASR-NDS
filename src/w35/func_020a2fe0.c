#include <nitro/types.h>

#pragma thumb on

extern int data_02120e60;
int func_020a3920(void *p, int a1, int a2, int a3);

int func_020a2fe0(void *p, int a1, int a2, int a3) {
    if (data_02120e60 != 1)
        return 2;
    if (p == 0)
        return 2;
    return func_020a3920(p, a1, a2, a3);
}

#pragma thumb reset
