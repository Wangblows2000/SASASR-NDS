// bss: 0x02120278-0x0212027c
#include <nitro/types.h>

#pragma thumb on

typedef struct { void *oam; void *task; u8 x8; } UnkStruct_02120278;
UnkStruct_02120278 *sWork_util_link_icon = 0;
void DWCUtilTask_Delete(int a, void *b);
void DWCUtilOam_Free(void *a);
void DWCUtilHeap_FreeAndClear(void **pp);

void DWCUtilLinkIcon_Destroy(void) {
    if (sWork_util_link_icon != NULL) {
        DWCUtilTask_Delete(0, sWork_util_link_icon->task);
        DWCUtilOam_Free(sWork_util_link_icon->oam);
        DWCUtilHeap_FreeAndClear((void **)&sWork_util_link_icon);
    }
}

#pragma thumb reset
