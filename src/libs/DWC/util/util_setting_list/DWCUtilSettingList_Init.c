#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    void *f0;
    u8 pad4[0x14 - 0x4];
    void *f14;
    W62Oam *f18[7];
    W62Oam *f34;
    u8 pad38[0x3c - 0x38];
    void *f3c;
    u8 pad40[0x42 - 0x40];
    u8 f42;
    u8 f43;
} UnkSub_02083ea8;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
    u8 pad6[2];
    UnkSub_02083ea8 *f8;
} UnkObj_02083ea8;

typedef struct {
    u8 pad0[0xe7];
    u8 fe7;
    u8 pade8[0xf4 - 0xe8];
    u8 ff4;
    u8 pad_f5;
    u8 ff6;
} UnkCtx_02083ea8;

extern UnkObj_02083ea8 sState_util_setting_list;
extern s8 kTitleDigitPositions_util_setting_list[];

UnkCtx_02083ea8 *DWCUtilConfig_GetEdited(void);
void DWCUtilSettingList_InitCursor(void);
void DWCUtilSettingList_LoadGraphics(void);
s32 DWCUtil_GetLanguage(void);
void DWCUtil_ShowStepBar(s32 a);
void DWCUtilHeadline_ShowSettingList(void);
void DWCUtilScrollBar_Create(s32 a, s32 b, s32 c, s32 d, s32 e);
void DWCUtilSettingList_DrawList(void);
void DWCUtilSettingList_DrawCursor(void);
void DWCUtilSettingList_VBlankTask(void);
void DWCUtilSettingList_PressTimerTask(void);
void DWCUtilSettingList_StartFadeIn(void);

void DWCUtilSettingList_Init(void) {
    UnkCtx_02083ea8 *p = DWCUtilConfig_GetEdited();
    s32 i;

    sState_util_setting_list.f8 = DWCUtilHeap_Alloc(0x48, 4);
    sState_util_setting_list.f8->f43 = p->ff6;
    sState_util_setting_list.f8->f42 = 0xc;
    DWCUtilSettingList_InitCursor();
    DWCUtilSettingList_LoadGraphics();
    if (sState_util_setting_list.f1 == 0) {
        DWCUtil_DrawTopMessage(0x30, kTitleDigitPositions_util_setting_list[DWCUtil_GetLanguage()], p->ff4 + 1);
    } else {
        DWCUtil_DrawTopMessage(0x45, -1, 0);
    }
    DWCUtil_ShowStepBar(1);
    DWCUtilHeadline_ShowSettingList();
    DWCUtilScrollBar_Create(2, 0x55, 0xf1, 0x41, sState_util_setting_list.f4 * 0x37 / 0x91);
    sState_util_setting_list.f8->f14 = DWCUtilText_CreateBgCanvas(0, 1);
    for (i = 0; i < 7; i++) {
        sState_util_setting_list.f8->f18[i] = DWCUtilCell_CreateOam(0, 0x29);
    }
    switch (p->fe7) {
    case 1:
        sState_util_setting_list.f8->f34 = DWCUtilCell_CreateOam(0, 0x50);
        sState_util_setting_list.f8->f34->f4 = (sState_util_setting_list.f8->f34->f4 & ~0xc00) | 0xc00;
        break;
    case 2:
        sState_util_setting_list.f8->f34 = DWCUtilCell_CreateOam(0, 0x51);
        sState_util_setting_list.f8->f34->f4 = (sState_util_setting_list.f8->f34->f4 & ~0xc00) | 0xc00;
        break;
    }
    sState_util_setting_list.f8->f3c = DWCUtilTask_Add(1, DWCUtilSettingList_VBlankTask, 0, 0x6e);
    sState_util_setting_list.f8->f0 = DWCUtilTask_Add(0, DWCUtilSettingList_PressTimerTask, 0, 0x78);
    DWCUtilSettingList_DrawList();
    DWCUtilSettingList_DrawCursor();
    DWCUtil_SetState(DWCUtilSettingList_StartFadeIn);
}

#pragma thumb reset
