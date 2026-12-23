// bss: 0x02120304-0x02120308
#include <nitro/types.h>
#include "libs/DWC/util/util_edit_addr.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_edit_text.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_oam.h"
#include "libs/DWC/util/util_setting_list.h"
#include "libs/DWC/util/util_text.h"
#include "libs/NitroSDK/gx/gx_load2d.h"

#pragma thumb on

DWCUtilEditTextWork *sWork_util_edit_addr = 0;

void DWCUtilEditAddr_Exit(void) {
    s32 idx;
    s32 n;
    DWCUtil_ClearTopMessage();
    DWCUtilOam_Free((u32 *)sWork_util_edit_addr->cursorOam);
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    ((void (*)(void *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210df0c, ((void (*)(void))GX_LoadOBJPltt));
    DWCUtilGx_HidePlanes(1, 1);
    DWCUtilGx_HidePlanes(0, 0x15);
    DWCUtil_GetSceneArgs((u8 *)&idx, 0);
    n = idx;
    if (n >= 3) {
        idx = ++n;
    }
    DWCUtil_SetTransition(2, 1);
    DWCUtil_SetSceneArgs(0, n + 3);
    DWCUtil_SetState((s32)DWCUtilSettingList_Init);
    DWCUtilHeap_FreeAndClear((u8 *)&sWork_util_edit_addr);
}

#pragma thumb reset
