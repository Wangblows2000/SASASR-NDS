// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

void func_0203f118(void *p);

#pragma thumb on
void func_0200a698(void *self, void **arr, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        if (arr[i] != NULL) {
            func_0203f118(arr[i]);
            arr[i] = NULL;
        }
    }
}
#pragma thumb reset
