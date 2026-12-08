#include <nitro/types.h>

#pragma thumb on

extern void *data_0212170c;
s32 func_0209ae5c(void *list);
void *func_0209ae60(void *list, s32 i);
void func_020b013c(void *p);

void func_020b0348(void) {
    s32 i;
    if (data_0212170c == 0 || func_0209ae5c(data_0212170c) == 0) {
        func_020b013c(0);
        return;
    }
    for (i = func_0209ae5c(data_0212170c) - 1; i >= 0; i--) {
        func_020b013c(func_0209ae60(data_0212170c, i));
    }
}

#pragma thumb reset
