#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 attr01;
    u16 attr2;
} UnkOam_020803bc;

typedef struct {
    u16 v;
    u16 pad[3];
} UnkEntry_020fd93c;

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad[6];
    UnkOam_020803bc *oam;
} UnkStruct_021202c8;

extern UnkStruct_021202c8 sWork_util_opt_menu;
extern UnkEntry_020fd93c kItemCursorRects_util_opt_menu[];
extern UnkEntry_020fd93c data_020fd93e[];
extern UnkEntry_020fd93c data_020fd940[];
extern UnkEntry_020fd93c data_020fd942[];
void DWCUtilOptMenu_LoadGraphics(void);
void DWCUtilHeadline_Show(s32 a);
void DWCUtilStepBar_LoadPicture(s32 a);
void DWCUtil_DrawTopMessage(s32 a, s32 b, s32 c);
UnkOam_020803bc *DWCUtilCell_CreateOam(s32 a, s32 b);
void DWCUtilCursor_ShowBox(u16 a, u16 b, u16 c, u16 d);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilOptMenu_StartFadeIn(void);

void DWCUtilOptMenu_Init(void) {
    s32 prio = 3;
    sWork_util_opt_menu.f1 = 0;
    DWCUtilOptMenu_LoadGraphics();
    DWCUtilHeadline_Show(0x10);
    DWCUtilStepBar_LoadPicture(prio);
    DWCUtil_DrawTopMessage(0x39, -1, 0);
    sWork_util_opt_menu.oam = DWCUtilCell_CreateOam(0, 0x5b);
    sWork_util_opt_menu.oam->attr01 = (sWork_util_opt_menu.oam->attr01 & 0xfe00ff00) | 0x00e00084;
    sWork_util_opt_menu.oam->attr2 = (sWork_util_opt_menu.oam->attr2 & ~0xc00) | (prio << 10);
    DWCUtilCursor_ShowBox(kItemCursorRects_util_opt_menu[sWork_util_opt_menu.f0].v, data_020fd940[sWork_util_opt_menu.f0].v,
                  data_020fd93e[sWork_util_opt_menu.f0].v, data_020fd942[sWork_util_opt_menu.f0].v);
    DWCUtil_SetState(DWCUtilOptMenu_StartFadeIn);
}

#pragma thumb reset
