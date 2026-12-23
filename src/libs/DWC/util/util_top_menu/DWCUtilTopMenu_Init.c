#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 v;
    u16 pad[3];
} UnkEntry_020fd8f4;

extern u8 sWork_util_top_menu;
extern UnkEntry_020fd8f4 kItemCursorRects_util_top_menu[];
extern UnkEntry_020fd8f4 data_020fd8f6[];
extern UnkEntry_020fd8f4 data_020fd8f8[];
extern UnkEntry_020fd8f4 data_020fd8fa[];
void DWCUtilTopMenu_LoadGraphics(void);
void DWCUtilHeadline_Show(s32 a);
void DWCUtil_DrawTopMessage(s32 a, s32 b, s32 c);
void DWCUtilStepBar_LoadPicture(s32 a);
void DWCUtilCursor_ShowBox(u16 a, u16 b, u16 c, u16 d);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilTopMenu_StartFadeIn(void);

void DWCUtilTopMenu_Init(void) {
    DWCUtilTopMenu_LoadGraphics();
    DWCUtilHeadline_Show(0);
    DWCUtil_DrawTopMessage(0x2e, -1, 0);
    DWCUtilStepBar_LoadPicture(4);
    DWCUtilCursor_ShowBox(kItemCursorRects_util_top_menu[sWork_util_top_menu].v, data_020fd8f8[sWork_util_top_menu].v,
                  data_020fd8f6[sWork_util_top_menu].v, data_020fd8fa[sWork_util_top_menu].v);
    DWCUtil_SetState(DWCUtilTopMenu_StartFadeIn);
}

#pragma thumb reset
