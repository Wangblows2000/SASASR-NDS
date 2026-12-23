// bss: 0x02120224-0x02120228
#include <nitro/types.h>

#pragma thumb on

typedef struct { void *x0; void *x4; u8 x8; u8 x9; } UnkStruct_02120224;
UnkStruct_02120224 *sWork_util_icon = 0;
void DWCUtilTask_Delete(int a, void *b);
void DWCUtilOam_Free(void *a);
void DWCUtilHeap_FreeAndClear(void **pp);

void DWCUtilIcon_Destroy(void) {
    DWCUtilTask_Delete(1, sWork_util_icon->x0);
    DWCUtilOam_Free(sWork_util_icon->x4);
    DWCUtilHeap_FreeAndClear((void **)&sWork_util_icon);
}

#pragma thumb reset
