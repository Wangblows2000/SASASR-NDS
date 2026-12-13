#include <nitro/types.h>

#pragma thumb on

s32 func_0209ae5c(void *a);
void func_0209af3c(void *a, s32 idx);

void func_0209b044(void *a) {
    s32 i;
    for (i = func_0209ae5c(a) - 1; i >= 0; i--) {
        func_0209af3c(a, i);
    }
}

#pragma thumb reset
