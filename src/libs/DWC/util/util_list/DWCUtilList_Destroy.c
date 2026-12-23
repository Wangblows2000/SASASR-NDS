#include <nitro/types.h>

#pragma thumb on

void DWCUtilHeap_FreeAndClear(void *p);

void DWCUtilList_Destroy(void *p) {
    DWCUtilHeap_FreeAndClear(&p);
}

#pragma thumb reset
