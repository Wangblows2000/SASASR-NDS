// bss: 0x02120368-0x0212036c
#include <nitro/types.h>
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_task.h"

#pragma thumb on

DWCUtilSoundWork *sWork_util_sound = 0;

void DWCUtilSound_Shutdown(void) {
    DWCUtilTask_DeleteLater((s32)NULL, (s32)sWork_util_sound->task);
    DWCUtilHeap_FreeAndClear((u8 *)&sWork_util_sound);
}

#pragma thumb reset
