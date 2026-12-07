// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

void func_0203d2ec(void *p);

#pragma thumb on
void func_0200a6bc(void *self, void **arr, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        if (arr[i] != NULL) {
            func_0203d2ec(arr[i]);
        }
    }
}
#pragma thumb reset
