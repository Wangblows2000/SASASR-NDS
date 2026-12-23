// bss: 0x02120378-0x0212037c
#include <nitro/types.h>
#include "libs/DWC/util/util_message_box.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_obj.h"
#include "libs/DWC/util/util_task.h"
#include "libs/DWC/util/util_text.h"

#define sWork_util_message_box data_02120378_ext

#undef sWork_util_message_box

#pragma thumb on

UnkStruct_02120378 *sWork_util_message_box = 0;

void DWCUtilMessageBox_DestroyTask(void *task) {
    s32 i;
    *(vu32 *)0x04000000 &= 0xffff1fff;
    DWCUtilObj_Destroy((DWCUtilObj *)sWork_util_message_box->f0);
    DWCUtilObj_Destroy((DWCUtilObj *)sWork_util_message_box->f4);
    for (i = 0; i < kButtonCounts_util_message_box[sWork_util_message_box->f1c]; i++) {
        if (sWork_util_message_box->f8[i] != 0) {
            DWCUtilObj_Destroy((DWCUtilObj *)sWork_util_message_box->f8[i]);
        }
    }
    DWCUtilText_DestroyObjCanvas((u8 *)sWork_util_message_box->f8[2]);
    DWCUtilTask_DeleteLater(1, (s32)task);
    DWCUtilHeap_FreeAndClear((u8 *)&sWork_util_message_box);
}

#pragma thumb reset
