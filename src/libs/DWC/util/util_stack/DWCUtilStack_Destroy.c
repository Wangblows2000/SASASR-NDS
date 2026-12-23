#include <nitro/types.h>

#pragma thumb on

void DWCUtilHeap_FreeAndClear(void *p);

void DWCUtilStack_Destroy(void *p) {
    DWCUtilHeap_FreeAndClear(&p);
}

#pragma thumb reset
