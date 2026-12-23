// bss: 0x02120304-0x02120308
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *f0;
    void *f4;
} UnkObj_02120304;

UnkObj_02120304 *sWork_util_edit_addr = 0;
extern u8 data_0210df0c[];
void DWCUtil_ClearTopMessage(void);
void DWCUtilOam_Free(void *p);
void DWCUtilText_DestroyBgCanvasOfScreen(s32 a);
void DWCUtil_LoadGraphic(void *p, void (*cb)(void));
void GX_LoadOBJPltt(void);
void DWCUtilGx_HidePlanes(s32 a, s32 b);
void DWCUtil_GetSceneArgs(s32 *out, s32 a);
void DWCUtil_SetTransition(s32 a, s32 b);
void DWCUtil_SetSceneArgs(s32 a, s32 b);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilSettingList_Init(void);
void DWCUtilHeap_FreeAndClear(void *p);

void DWCUtilEditAddr_Exit(void) {
    s32 idx;
    s32 n;
    DWCUtil_ClearTopMessage();
    DWCUtilOam_Free(sWork_util_edit_addr->f4);
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    DWCUtil_LoadGraphic(data_0210df0c, GX_LoadOBJPltt);
    DWCUtilGx_HidePlanes(1, 1);
    DWCUtilGx_HidePlanes(0, 0x15);
    DWCUtil_GetSceneArgs(&idx, 0);
    n = idx;
    if (n >= 3) {
        idx = ++n;
    }
    DWCUtil_SetTransition(2, 1);
    DWCUtil_SetSceneArgs(0, n + 3);
    DWCUtil_SetState(DWCUtilSettingList_Init);
    DWCUtilHeap_FreeAndClear(&sWork_util_edit_addr);
}

#pragma thumb reset
