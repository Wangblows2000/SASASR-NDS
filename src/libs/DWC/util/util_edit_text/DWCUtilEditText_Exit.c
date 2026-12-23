// bss: 0x02120300-0x02120304
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *win;      /* 0x00 */
    void *oam;      /* 0x04 */
    u8 pad8[0x22];
    u8 f2a;         /* 0x2a */
} UnkObj_02120300;

UnkObj_02120300 *sWork_util_edit_text = 0;
extern u8 data_0210de6c[];
void DWCUtil_ClearTopMessage(void);
void DWCUtilOam_Free(void *p);
void DWCUtilText_DestroyBgCanvasOfScreen(s32 a);
void DWCUtil_LoadGraphic(void *a, void (*cb)(void));
void DWCUtilGx_HidePlanes(s32 a, s32 b);
void DWCUtil_GetSceneArgs(s32 *out, s32 *out2);
void DWCUtil_SetTransition(s32 a, s32 b);
void DWCUtil_SetSceneArgs(s32 a, s32 b);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilHeap_FreeAndClear(void **p);
void GX_LoadOBJPltt(void);
void DWCUtilSettingList_Init(void);
void DWCUtilApList_Init(void);
void DWCUtilStartTest_Init(void);

void DWCUtilEditText_Exit(void) {
    s32 idx;
    s32 mode;
    void (*next)(void);
    DWCUtil_ClearTopMessage();
    DWCUtilOam_Free(sWork_util_edit_text->oam);
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    DWCUtil_LoadGraphic(data_0210de6c, GX_LoadOBJPltt);
    DWCUtilGx_HidePlanes(1, 1);
    DWCUtilGx_HidePlanes(0, 0x15);
    DWCUtil_GetSceneArgs(&idx, &mode);
    if (mode == 0) {
        DWCUtil_SetTransition(2, 1);
        DWCUtil_SetSceneArgs(0, idx);
        next = DWCUtilSettingList_Init;
    } else if (sWork_util_edit_text->f2a == 0) {
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetSceneArgs(1, 0);
        next = DWCUtilApList_Init;
    } else {
        DWCUtil_SetTransition(0, 0);
        DWCUtil_SetSceneArgs(0, 1);
        next = DWCUtilStartTest_Init;
    }
    DWCUtil_SetState(next);
    DWCUtilHeap_FreeAndClear((void **)&sWork_util_edit_text);
}

#pragma thumb reset
