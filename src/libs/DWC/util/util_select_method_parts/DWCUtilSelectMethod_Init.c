#include <nitro/types.h>
#include "base.h"

typedef struct DWCUtilSelectMethodWork DWCUtilSelectMethodWork;
typedef struct UnkCtx_02086d18 UnkCtx_02086d18;
typedef struct W62RectField W62RectField;

struct DWCUtilSelectMethodWork {
    /* 000 */ s8 lowerItem;  /* last item of the lower row, target of table value -2; never 0 */
    /* 001 */ s8 item;  /* DWCUtilMethod under the cursor; kept between visits */
    /* 002 */ u8 isDecided;  /* 1 = OK, 0 = back to the connection list */
    /* 003 */ u8 pad_3;
    /* 004 */ void *highlightPalette;  /* ybBgStep21.ncl, freed with DWCUtilFile_Unload */
};

struct W62RectField {
    u16 v;
    u16 pad[3];
};

struct UnkCtx_02086d18 {
    u8 pad0[0xf4];
    u8 ff4;
};

void DWCUtil_SetState(void (*cb)(void));
void DWCUtil_DrawTopMessage(s32 a, s32 b, s32 c);

extern W62RectField kItemCursorRects_util_select_method[][4];
extern W62RectField data_020fdcc6[][4];
extern W62RectField data_020fdcc8[][4];
extern W62RectField data_020fdcca[][4];

void DWCUtilCursor_ShowBox(s32 a, s32 b, s32 c, s32 d);
s32 DWCUtil_HasOption(s32 a);

#pragma thumb on

extern DWCUtilSelectMethodWork sWork_util_select_method;
extern s8 kSlotDigitPos_util_select_method[];

UnkCtx_02086d18 *DWCUtilConfig_GetEdited(void);
s32 DWCUtil_GetLanguage(void);
void DWCUtilSelectMethod_LoadGraphics(void);
void DWCUtilHeadline_ShowConnectionSettings(void);
void DWCUtil_ShowStepBar(s32 a);
void DWCUtilSelectMethod_StartFadeIn(void);

void DWCUtilSelectMethod_Init(void) {
    UnkCtx_02086d18 *p = DWCUtilConfig_GetEdited();

    sWork_util_select_method.isDecided = 0;
    if (sWork_util_select_method.lowerItem == 0) {
        sWork_util_select_method.lowerItem = 1;
    }
    if (DWCUtil_GetLanguage()) {
        if (sWork_util_select_method.item == 2) {
            sWork_util_select_method.item = 0;
        }
        if (sWork_util_select_method.lowerItem == 2) {
            sWork_util_select_method.lowerItem = 1;
        }
    }
    DWCUtilSelectMethod_LoadGraphics();
    DWCUtilHeadline_ShowConnectionSettings();
    DWCUtil_DrawTopMessage(0x32, kSlotDigitPos_util_select_method[DWCUtil_GetLanguage()], p->ff4 + 1);
    DWCUtil_ShowStepBar(1);
    DWCUtilCursor_ShowBox(kItemCursorRects_util_select_method[DWCUtil_HasOption(1)][sWork_util_select_method.item].v,
                  data_020fdcc8[DWCUtil_HasOption(1)][sWork_util_select_method.item].v,
                  data_020fdcc6[DWCUtil_HasOption(1)][sWork_util_select_method.item].v,
                  data_020fdcca[DWCUtil_HasOption(1)][sWork_util_select_method.item].v);
    DWCUtil_SetState(DWCUtilSelectMethod_StartFadeIn);
}

#pragma thumb reset
