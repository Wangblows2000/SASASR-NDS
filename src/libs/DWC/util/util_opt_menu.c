#include <nitro/types.h>
#include "libs/DWC/util/util_opt_menu.h"
#include "libs/DWC/bm/dwc_backup.h"
#include "libs/DWC/bm/dwc_util_wifiidtool.h"
#include "libs/DWC/util/util_bg.h"
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_cell.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_cursor.h"
#include "libs/DWC/util/util_erase.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_file.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_headline.h"
#include "libs/DWC/util/util_info.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_move_warning.h"
#include "libs/DWC/util/util_oam.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_step_bar.h"
#include "libs/DWC/util/util_top_menu.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSystem/g2d/types.h"

typedef struct UnkEntry_020fd93c UnkEntry_020fd93c;
typedef struct UnkStruct_021202c8_DWCUtilOptMenu_CheckResult UnkStruct_021202c8_DWCUtilOptMenu_CheckResult;
typedef struct UnkStruct_021202c8_DWCUtilOptMenu_HandleInput UnkStruct_021202c8_DWCUtilOptMenu_HandleInput;
typedef struct UnkStruct_021202c8_DWCUtilOptMenu_LoadGraphics UnkStruct_021202c8_DWCUtilOptMenu_LoadGraphics;

struct UnkStruct_021202c8_DWCUtilOptMenu_CheckResult {
    u8 f0;
    u8 f1;
};

struct UnkEntry_020fd93c {
    u16 v;
    u16 pad[3];
};

struct UnkStruct_021202c8_DWCUtilOptMenu_HandleInput {
    u8 f0;
    u8 f1;
};

struct UnkStruct_021202c8_DWCUtilOptMenu_LoadGraphics {
    u32 x0;
    void *x4;
};

#pragma thumb on

void DWCUtilOptMenu_Init(void) {
    s32 prio = 3;
    (*(DWCUtilOptMenuWork *)sWork_util_opt_menu).isDecided = 0;
    DWCUtilOptMenu_LoadGraphics();
    DWCUtilHeadline_Show(0x10);
    DWCUtilStepBar_LoadPicture(prio);
    DWCUtil_DrawTopMessage((void *)0x39, (void *)-1, 0);
    (*(DWCUtilOptMenuWork *)sWork_util_opt_menu).icon = (GXOamAttr *)DWCUtilCell_CreateOam(0, 0x5b);
    (*(DWCUtilOptMenuWork *)sWork_util_opt_menu).icon->attr01 = ((*(DWCUtilOptMenuWork *)sWork_util_opt_menu).icon->attr01 & 0xfe00ff00) | 0x00e00084;
    (*(DWCUtilOptMenuWork *)sWork_util_opt_menu).icon->attr2 = ((*(DWCUtilOptMenuWork *)sWork_util_opt_menu).icon->attr2 & ~0xc00) | (prio << 10);
    DWCUtilCursor_ShowBox(((UnkEntry_020fd93c *)kItemCursorRects_util_opt_menu)[(*(DWCUtilOptMenuWork *)sWork_util_opt_menu).selection].v, ((UnkEntry_020fd93c *)data_020fd940)[(*(DWCUtilOptMenuWork *)sWork_util_opt_menu).selection].v,
                  ((UnkEntry_020fd93c *)data_020fd93e)[(*(DWCUtilOptMenuWork *)sWork_util_opt_menu).selection].v, ((UnkEntry_020fd93c *)data_020fd942)[(*(DWCUtilOptMenuWork *)sWork_util_opt_menu).selection].v);
    DWCUtil_SetState((s32)DWCUtilOptMenu_StartFadeIn);
}

#define REG_DB_BG0CNT (*(vu16 *)0x04001008)
#define REG_DB_BG1CNT (*(vu16 *)0x0400100a)
#define REG_BG1CNT (*(vu16 *)0x0400000a)
#define REG_BG2CNT (*(vu16 *)0x0400000c)

void DWCUtilOptMenu_LoadGraphics(void) {
    UnkName16_0208044c n1 = data_020fd954;
    UnkName17_0208044c n2 = data_020fd96c;
    DWCWiFiInfo id;
    u8 *p;
    s32 i;
    u8 *src;
    u8 *dst;

    ((void (*)(char *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210dcf4, ((void (*)(void))GX_LoadBG2Char));
    ((void (*)(char *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210dd0c, ((void (*)(void))GX_LoadBG2Scr));
    (*(UnkStruct_021202c8_DWCUtilOptMenu_LoadGraphics *)sWork_util_opt_menu).x4 = DWCUtilFile_Load((const char *)DWCUtil_LocalizePath(n2.s), 0, 4);
    p = DWCUtilFile_Load((const char *)DWCUtil_LocalizePath(n1.s), 0, 4);
    DWCi_BM_GetWiFiInfo((UnkStruct_02073dec *)&id);
    if (id.userId == 0) {
        src = p + 0xc0;
        dst = p + 0x40;
        for (i = 0; i < 2; i++) {
            MI_CpuCopy8(src, dst, 0x20);
            src += 0x20;
            dst += 0x20;
        }
    }
    DC_FlushRange(p, 0x200);
    GX_LoadBGPltt((s32)p, 0, 0x200);
    ((void (*)(void *))DWCUtilFile_Unload)(p);
    REG_DB_BG0CNT = (u16)((REG_DB_BG0CNT & ~3) | 3);
    REG_DB_BG1CNT = (u16)((REG_DB_BG1CNT & ~3) | 3);
    REG_BG1CNT = (u16)((REG_BG1CNT & ~3) | 3);
    REG_BG2CNT = (u16)((REG_BG2CNT & ~3) | 3);
}

void DWCUtilOptMenu_StartFadeIn(void) {
    DWCUtilFade_Start(2, 1, 1, 8);
    DWCUtilFade_Start(2, 0, 0x14, 8);
    DWCUtilGx_ShowPlanes(1, 1);
    DWCUtilGx_ShowPlanes(0, 0x14);
    DWCUtil_SetState((u32)DWCUtilOptMenu_WaitFadeIn);
}

void DWCUtilOptMenu_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtil_ShowButtonBar(0);
            DWCUtil_SetState((u32)DWCUtilOptMenu_WaitButtonsOpen);
        }
    }
}

void DWCUtilOptMenu_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        ((s32 (*)())DWCUtilButtonBar_EnableInput)(t0, -2);
        DWCUtil_SetState((u32)DWCUtilOptMenu_Main);
    }
}

void DWCUtilOptMenu_Main(void) {
    DWCUtilOptMenu_HandleInput();
    DWCUtilOptMenu_unk_02080684();
    DWCUtilOptMenu_CheckResult();
}

void DWCUtilOptMenu_HandleInput(void) {
    u32 i;
    for (i = 0; i < 3; i++) {
        if (DWCUtilInput_IsTouchPressed((u8 *)&kItemTouchRects_util_opt_menu[i])) {
            DWCUtilButtonBar_Press(1);
            (*(UnkStruct_021202c8_DWCUtilOptMenu_HandleInput *)sWork_util_opt_menu).f0 = i;
            DWCUtilCursor_ShowBox(((UnkEntry_020fd93c *)kItemCursorRects_util_opt_menu)[(*(UnkStruct_021202c8_DWCUtilOptMenu_HandleInput *)sWork_util_opt_menu).f0].v, ((UnkEntry_020fd93c *)data_020fd940)[(*(UnkStruct_021202c8_DWCUtilOptMenu_HandleInput *)sWork_util_opt_menu).f0].v,
                          ((UnkEntry_020fd93c *)data_020fd93e)[(*(UnkStruct_021202c8_DWCUtilOptMenu_HandleInput *)sWork_util_opt_menu).f0].v, ((UnkEntry_020fd93c *)data_020fd942)[(*(UnkStruct_021202c8_DWCUtilOptMenu_HandleInput *)sWork_util_opt_menu).f0].v);
            return;
        }
    }
    if (DWCUtilInput_IsKeyPressed(1)) {
        DWCUtilButtonBar_Press(1);
    } else if (DWCUtilInput_IsKeyPressed(2)) {
        DWCUtilButtonBar_Press(0);
    } else if (DWCUtilInput_IsKeyRepeated(0x40)) {
        DWCUtilOptMenu_MoveSelection(1);
    } else if (DWCUtilInput_IsKeyRepeated(0x80)) {
        DWCUtilOptMenu_MoveSelection(3);
    }
}

void DWCUtilOptMenu_unk_02080684(void) {
}

void DWCUtilOptMenu_CheckResult(void) {
    DWCWiFiInfo info;
    switch (DWCUtilButtonBar_GetPressed()) {
    case 0:
        DWCUtilSound_PlaySe(7);
        break;
    case 1:
        DWCi_BM_GetWiFiInfo((UnkStruct_02073dec *)&info);
        if ((*(UnkStruct_021202c8_DWCUtilOptMenu_CheckResult *)sWork_util_opt_menu).f0 != 0 && info.userId == 0) {
            s32 n = 9;
            DWCUtilSound_PlaySe(n);
            DWCUtilButtonBar_SetPressed(n - 10);
            return;
        }
        DWCUtilSound_PlaySe(6);
        DWCUtilOptMenu_HighlightSelectedItem();
        (*(UnkStruct_021202c8_DWCUtilOptMenu_CheckResult *)sWork_util_opt_menu).f1 = 1;
        break;
    default:
        return;
    }
    DWCUtil_SetState((s32)DWCUtilOptMenu_BeginClose);
}

void DWCUtilOptMenu_BeginClose(void) {
    DWCUtilButtonBar_DisableInput();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilOptMenu_StartFadeOut);
}

void DWCUtilOptMenu_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = *(u8 *)((u8 *)sWork_util_opt_menu + 0x1);
        if (t1 != 0) {
            ((s32 (*)())DWCUtilButtonBar_Close)(t1);
        }
        DWCUtilFade_Start(3, 1, 1, 8);
        DWCUtilFade_Start(3, 0, 0x14, 8);
        DWCUtil_SetState((u32)DWCUtilOptMenu_WaitFadeOut);
    }
}

void DWCUtilOptMenu_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if (!DWCUtilButtonBar_IsClosed()) {
        return;
    }
    DWCUtilOam_Free((u32 *)(*(DWCUtilOptMenuWork *)sWork_util_opt_menu).icon);
    DWCUtilCursor_Hide();
    DWCUtil_ClearTopMessage();
    ((void (*)(void *))DWCUtilFile_Unload)((*(DWCUtilOptMenuWork *)sWork_util_opt_menu).highlightPalette);
    DWCUtilGx_HidePlanes(1, 1);
    DWCUtilGx_HidePlanes(0, 0x14);
    if ((*(DWCUtilOptMenuWork *)sWork_util_opt_menu).isDecided == 0) {
        DWCUtil_SetTransition(0, 0);
        DWCUtil_SetState((s32)DWCUtilTopMenu_Init);
        return;
    }
    switch ((*(DWCUtilOptMenuWork *)sWork_util_opt_menu).selection) {
    case 0:
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState((s32)DWCUtilInfo_Init);
        break;
    case 1:
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState((s32)DWCUtilErase_Init);
        break;
    case 2:
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState((s32)DWCUtilMoveWarning_Init);
        break;
    }
}

void DWCUtilOptMenu_MoveSelection(s32 p0) {
    s32 v0 = (s32)p0;
    s32 v1;
    if ((s32)p0 == 1) {
        v0 = (*(u8 *)sWork_util_opt_menu + 0x2);
        v1 = (s32)sWork_util_opt_menu;
    } else {
        v0 = (*(u8 *)sWork_util_opt_menu + 0x1);
        v1 = (s32)sWork_util_opt_menu;
    }
    s32 t2 = FX_ModS32(v0, 3);
    *(u8 *)v1 = t2;
    DWCUtilSound_PlaySe(8);
    DWCUtilCursor_ShowBox(*(u16 *)((u8 *)kItemCursorRects_util_opt_menu + (*(u8 *)sWork_util_opt_menu << 3)), *(u16 *)((u8 *)data_020fd940 + (*(u8 *)sWork_util_opt_menu << 3)), *(u16 *)((u8 *)data_020fd93e + (*(u8 *)sWork_util_opt_menu << 3)), *(u16 *)((u8 *)data_020fd942 + (*(u8 *)sWork_util_opt_menu << 3)));
}

void DWCUtilOptMenu_HighlightSelectedItem(void) {
    DWCUtilBg_TransferPaletteRow(*(u32 *)((u8 *)sWork_util_opt_menu + 0x4), *(u8 *)((u8 *)kItemPaletteRow_util_opt_menu + *(u8 *)sWork_util_opt_menu), *(u8 *)((u8 *)kItemPaletteRow_util_opt_menu + *(u8 *)sWork_util_opt_menu));
}

#pragma thumb reset

