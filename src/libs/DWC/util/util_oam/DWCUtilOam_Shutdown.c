// bss: 0x021203c8-0x021203cc
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pools[2][0x400];     /* 0x000 */
    void *queues[2];        /* 0x800 */
    void *task;             /* 0x808 */
} UnkStruct_021203c8;

extern void DWCUtilTask_Delete(s32 a, void *task);
extern void DWCUtilHeap_FreeAndClear(void *p);

UnkStruct_021203c8 *sWork_util_oam = 0;

void DWCUtilOam_Shutdown(void) {
    DWCUtilTask_Delete(1, sWork_util_oam->task);
    DWCUtilHeap_FreeAndClear(&sWork_util_oam);
}

#pragma thumb reset
