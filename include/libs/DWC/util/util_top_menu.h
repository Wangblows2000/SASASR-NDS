#ifndef LIBS_DWC_UTIL_UTIL_TOP_MENU_H
#define LIBS_DWC_UTIL_UTIL_TOP_MENU_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/util/util_keyboard.h"

typedef struct DWCUtilTopMenu DWCUtilTopMenu;
typedef struct UnkName_020fd904 UnkName_020fd904;
typedef struct UnkPair_020fd8e0 UnkPair_020fd8e0;

struct UnkPair_020fd8e0 {
    u8 v[2];
};

struct UnkName_020fd904 {
    char name[0x16];
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkPair_020fd8e0 kItemPaletteRow_util_top_menu;
extern u8 kItemTouchRects_util_top_menu[][8];
extern u8 kItemCursorRects_util_top_menu[];
extern u8 data_020fd8f6[];
extern u8 data_020fd8f8[];
extern u8 data_020fd8fa[];
extern UnkName_020fd904 data_020fd904;
extern u8 data_0210dc2c[];
extern u8 data_0210dc44[];
extern u8 data_0210dc5c[];
extern DWCUtilTopMenu sWork_util_top_menu;

void DWCUtilTopMenu_Init(void);
void DWCUtilTopMenu_LoadGraphics(void);
void DWCUtilTopMenu_StartFadeIn(void);
void DWCUtilTopMenu_WaitFadeIn(void);
void DWCUtilTopMenu_WaitButtonsOpen(void);
void DWCUtilTopMenu_Main(void);
void DWCUtilTopMenu_HandleInput(void);
void DWCUtilTopMenu_unk_0207faf0(void);
void DWCUtilTopMenu_CheckResult(void);
void DWCUtilTopMenu_BeginClose(void);
void DWCUtilTopMenu_StartFadeOut(void);
void DWCUtilTopMenu_WaitFadeOut(void);
void DWCUtilTopMenu_MoveSelection(s32 p0);
void DWCUtilTopMenu_HighlightSelectedItem(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_TOP_MENU_H */
