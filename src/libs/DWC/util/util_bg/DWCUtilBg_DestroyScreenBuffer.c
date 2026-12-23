// bss: 0x02120350-0x02120354
#include <nitro/types.h>

#pragma thumb on

u32 *sWork_util_bg = 0;
void DWCUtilTask_Delete(s32 a, u32 b);
void DWCUtilHeap_FreeAndClear(u32 **p);

void DWCUtilBg_DestroyScreenBuffer(void) {
    DWCUtilTask_Delete(1, *sWork_util_bg);
    DWCUtilHeap_FreeAndClear(&sWork_util_bg);
}

#pragma thumb reset
