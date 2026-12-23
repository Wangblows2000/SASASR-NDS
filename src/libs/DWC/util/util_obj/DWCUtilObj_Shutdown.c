// bss: 0x02120390-0x02120394
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x220];
    u32 f220;
    u32 f224;
} UnkStruct_02120390;

extern void DWCUtilList_Destroy(u32 v);
extern void DWCUtilStack_Destroy(u32 v);
extern void DWCUtilHeap_FreeAndClear(void *p);

UnkStruct_02120390 *sAllocators_util_obj = 0;

void DWCUtilObj_Shutdown(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        DWCUtilList_Destroy(sAllocators_util_obj[i].f220);
        DWCUtilStack_Destroy(sAllocators_util_obj[i].f224);
    }
    DWCUtilHeap_FreeAndClear(&sAllocators_util_obj);
}

#pragma thumb reset
