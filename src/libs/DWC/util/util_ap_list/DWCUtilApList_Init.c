#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xc];
    void *win;      /* 0x0c */
    u8 pad10[0x2c];
    void *task;     /* 0x3c */
    u8 pad40[0x11];
    u8 f51;         /* 0x51 */
    u8 pad52[0xa];
} UnkObj_021202f8;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    UnkObj_021202f8 *obj;
} UnkStruct_021202f8;

extern UnkStruct_021202f8 sState_util_ap_list;
void *DWCUtilHeap_Alloc(u32 size, u32 align);
void DWCUtil_GetSceneArgs(u32 *out, s32 a);
u8 DWCUtilApScan_GetResults(UnkObj_021202f8 *obj);
void DWCUtilApList_LoadGraphics(void);
void DWCUtilHeadline_ShowConnectionSettings(void);
void DWCUtil_DrawTopMessage(s32 a, s32 b, s32 c);
void DWCUtil_ShowStepBar(s32 a);
void DWCUtilApList_InitScrollBar(void);
void DWCUtilApList_InitSprites(void);
void *DWCUtilText_CreateBgCanvas(s32 a, s32 b);
void *DWCUtilTask_Add(s32 a, void (*cb)(void), s32 c, s32 d);
void DWCUtilApList_DrawList(void);
void DWCUtilApList_DrawCursor(void);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilApList_VBlankTask(void);
void DWCUtilApList_StartFadeIn(void);

void DWCUtilApList_Init(void) {
    u32 val;
    sState_util_ap_list.obj = DWCUtilHeap_Alloc(sizeof(UnkObj_021202f8), 4);
    DWCUtil_GetSceneArgs(&val, 0);
    if (val == 0) {
        sState_util_ap_list.f0 = 0;
        sState_util_ap_list.f2 = 0;
    }
    sState_util_ap_list.obj->f51 = DWCUtilApScan_GetResults(sState_util_ap_list.obj);
    DWCUtilApList_LoadGraphics();
    DWCUtilHeadline_ShowConnectionSettings();
    DWCUtil_DrawTopMessage(0x34, -1, 0);
    DWCUtil_ShowStepBar(2);
    DWCUtilApList_InitScrollBar();
    DWCUtilApList_InitSprites();
    sState_util_ap_list.obj->win = DWCUtilText_CreateBgCanvas(0, 0);
    sState_util_ap_list.obj->task = DWCUtilTask_Add(1, DWCUtilApList_VBlankTask, 0, 0x6e);
    DWCUtilApList_DrawList();
    DWCUtilApList_DrawCursor();
    DWCUtil_SetState(DWCUtilApList_StartFadeIn);
}

#pragma thumb reset
