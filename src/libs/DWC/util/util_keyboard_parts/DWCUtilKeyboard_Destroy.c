// bss: 0x0212027c-0x02120280
#include <nitro/types.h>
#include "libs/DWC/util/util_keyboard.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_oam.h"
#include "libs/DWC/util/util_obj.h"
#include "libs/DWC/util/util_task.h"
#include "libs/DWC/util/util_text.h"

#pragma thumb on

UnkStruct_0212027c_DWCUtilKeyboard_Destroy *sWork_util_keyboard = 0;

void DWCUtilKeyboard_Destroy(void *task) {
    s32 i;
    s32 j;
    DWCUtilTask_DeleteLater(0, (s32)task);
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 4; i++) {
            DWCUtilText_DestroyObjCanvas((u8 *)sWork_util_keyboard->f0[j][i]);
            if (j == 0) {
                DWCUtilObj_Destroy((DWCUtilObj *)sWork_util_keyboard->f104[i]);
            }
        }
    }
    for (i = 0; i < 2; i++) {
        DWCUtilObj_Destroy((DWCUtilObj *)sWork_util_keyboard->ffc[i]);
    }
    for (i = 0; i < 4; i++) {
        DWCUtilOam_Free(sWork_util_keyboard->fec[i]);
    }
    for (i = 0; i < 0x2f; i++) {
        DWCUtilOam_Free(sWork_util_keyboard->f30[i]);
    }
    DWCUtilHeap_FreeAndClear((u8 *)&sWork_util_keyboard);
}

#pragma thumb reset
