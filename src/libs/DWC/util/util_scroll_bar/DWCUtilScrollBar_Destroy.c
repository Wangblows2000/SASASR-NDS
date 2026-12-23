// bss: 0x0212035c-0x02120360
#include <nitro/types.h>
#define sScrollBar_util_scroll_bar data_0212035c_ext
#include <w29/snd35c.h>
#undef sScrollBar_util_scroll_bar

#pragma thumb on

UnkStruct_0212035c *sScrollBar_util_scroll_bar = 0;
void DWCUtilTask_Delete(s32 a, u32 b);
void DWCUtilObj_Destroy(u32 h);
void DWCUtilHeap_FreeAndClear(void **p);

void DWCUtilScrollBar_Destroy(void) {
    DWCUtilTask_Delete(0, sScrollBar_util_scroll_bar->fc);
    DWCUtilObj_Destroy(sScrollBar_util_scroll_bar->f0);
    DWCUtilHeap_FreeAndClear((void **)&sScrollBar_util_scroll_bar);
}

#pragma thumb reset
