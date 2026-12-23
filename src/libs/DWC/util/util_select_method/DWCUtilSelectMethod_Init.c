#include <nitro/types.h>
#include <w62/w62.h>
#include <w62/rect.h>

#pragma thumb on

typedef struct {
    s8 f0;
    s8 f1;
    u8 f2;
    u8 f3;
    void *f4;
} UnkStruct_02086d18;

typedef struct {
    u8 pad0[0xf4];
    u8 ff4;
} UnkCtx_02086d18;

extern UnkStruct_02086d18 sWork_util_select_method;
extern s8 kSlotDigitPos_util_select_method[];

UnkCtx_02086d18 *DWCUtilConfig_GetEdited(void);
s32 DWCUtil_GetLanguage(void);
void DWCUtilSelectMethod_LoadGraphics(void);
void DWCUtilHeadline_ShowConnectionSettings(void);
void DWCUtil_ShowStepBar(s32 a);
void DWCUtilSelectMethod_StartFadeIn(void);

void DWCUtilSelectMethod_Init(void) {
    UnkCtx_02086d18 *p = DWCUtilConfig_GetEdited();

    sWork_util_select_method.f2 = 0;
    if (sWork_util_select_method.f0 == 0) {
        sWork_util_select_method.f0 = 1;
    }
    if (DWCUtil_GetLanguage()) {
        if (sWork_util_select_method.f1 == 2) {
            sWork_util_select_method.f1 = 0;
        }
        if (sWork_util_select_method.f0 == 2) {
            sWork_util_select_method.f0 = 1;
        }
    }
    DWCUtilSelectMethod_LoadGraphics();
    DWCUtilHeadline_ShowConnectionSettings();
    DWCUtil_DrawTopMessage(0x32, kSlotDigitPos_util_select_method[DWCUtil_GetLanguage()], p->ff4 + 1);
    DWCUtil_ShowStepBar(1);
    DWCUtilCursor_ShowBox(kItemCursorRects_util_select_method[DWCUtil_HasOption(1)][sWork_util_select_method.f1].v,
                  data_020fdcc8[DWCUtil_HasOption(1)][sWork_util_select_method.f1].v,
                  data_020fdcc6[DWCUtil_HasOption(1)][sWork_util_select_method.f1].v,
                  data_020fdcca[DWCUtil_HasOption(1)][sWork_util_select_method.f1].v);
    DWCUtil_SetState(DWCUtilSelectMethod_StartFadeIn);
}

#pragma thumb reset
