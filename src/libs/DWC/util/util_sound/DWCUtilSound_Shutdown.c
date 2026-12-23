// bss: 0x02120368-0x0212036c
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xa8];
    void *fa8;
} UnkStruct_02120368;

UnkStruct_02120368 *sWork_util_sound = 0;
void DWCUtilTask_DeleteLater(void *p, void *cb);
void DWCUtilHeap_FreeAndClear(void **p);

void DWCUtilSound_Shutdown(void) {
    DWCUtilTask_DeleteLater(NULL, sWork_util_sound->fa8);
    DWCUtilHeap_FreeAndClear((void **)&sWork_util_sound);
}

#pragma thumb reset
