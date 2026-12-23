// bss: 0x021203a0-0x021203a4
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *p;
} UnkHandle_0208ce60;

typedef struct {
    u8 obj[2][8];       /* 0x000 */
    u8 pool[0x660];     /* 0x010 */
    void *queue;        /* 0x670 */
    UnkHandle_0208ce60 files[2]; /* 0x674 */
} UnkStruct_021203a0;

extern void DWCUtilFile_Unload(UnkHandle_0208ce60 h);
extern void DWCUtilStack_Destroy(void *q);
extern void DWCUtilHeap_FreeAndClear(void *p);

UnkStruct_021203a0 *sWork_util_text = 0;

void DWCUtilText_Shutdown(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        DWCUtilFile_Unload(sWork_util_text->files[i]);
    }
    DWCUtilStack_Destroy(sWork_util_text->queue);
    DWCUtilHeap_FreeAndClear(&sWork_util_text);
}

#pragma thumb reset
