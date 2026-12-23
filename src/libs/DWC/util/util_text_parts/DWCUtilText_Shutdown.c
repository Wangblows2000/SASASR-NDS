// bss: 0x021203a0-0x021203a4
#include <nitro/types.h>
#include "libs/DWC/util/util_text.h"
#include "libs/DWC/util/util_file.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_stack.h"

typedef struct UnkHandle_0208ce60 UnkHandle_0208ce60;

struct UnkHandle_0208ce60 {
    void *p;
};

#pragma thumb on

DWCUtilTextWork *sWork_util_text = 0;

void DWCUtilText_Shutdown(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        ((void (*)(UnkHandle_0208ce60))DWCUtilFile_Unload)(((UnkHandle_0208ce60 *)&sWork_util_text->fontFiles)[i]);
    }
    DWCUtilStack_Destroy(sWork_util_text->freeObjCanvases);
    DWCUtilHeap_FreeAndClear((u8 *)&sWork_util_text);
}

#pragma thumb reset
