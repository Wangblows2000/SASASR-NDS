#include <nitro/types.h>

#pragma thumb on

extern void **data_02120270;
void func_0208c7f0(void *obj);

void func_0207ca58(void) {
    int i;
    for (i = 0; i < 4; i++) {
        if (data_02120270[i] != NULL) {
            func_0208c7f0(data_02120270[i]);
            data_02120270[i] = NULL;
        }
    }
}

#pragma thumb reset
