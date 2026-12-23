// bss: 0x02120300-0x02120304
#include <nitro/types.h>
#include "libs/DWC/util/util_edit_text.h"
#include "libs/DWC/util/util_ap_list.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_oam.h"
#include "libs/DWC/util/util_setting_list.h"
#include "libs/DWC/util/util_start_test.h"
#include "libs/DWC/util/util_text.h"
#include "libs/NitroSDK/gx/gx_load2d.h"

#pragma thumb on

DWCUtilEditTextWork *sWork_util_edit_text = 0;

void DWCUtilEditText_Exit(void) {
    s32 idx;
    s32 mode;
    void (*next)(void);
    DWCUtil_ClearTopMessage();
    DWCUtilOam_Free((u32 *)sWork_util_edit_text->cursorOam);
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    ((void (*)(void *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210de6c, ((void (*)(void))GX_LoadOBJPltt));
    DWCUtilGx_HidePlanes(1, 1);
    DWCUtilGx_HidePlanes(0, 0x15);
    DWCUtil_GetSceneArgs((u8 *)&idx, (u8 *)&mode);
    if (mode == 0) {
        DWCUtil_SetTransition(2, 1);
        DWCUtil_SetSceneArgs(0, idx);
        next = DWCUtilSettingList_Init;
    } else if (sWork_util_edit_text->result == 0) {
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetSceneArgs(1, 0);
        next = DWCUtilApList_Init;
    } else {
        DWCUtil_SetTransition(0, 0);
        DWCUtil_SetSceneArgs(0, 1);
        next = DWCUtilStartTest_Init;
    }
    DWCUtil_SetState((s32)next);
    DWCUtilHeap_FreeAndClear((u8 *)&sWork_util_edit_text);
}

#pragma thumb reset
