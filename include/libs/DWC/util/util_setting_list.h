#ifndef LIBS_DWC_UTIL_UTIL_SETTING_LIST_H
#define LIBS_DWC_UTIL_UTIL_SETTING_LIST_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/util/util_edit_text.h"

typedef struct DWCUtilSettingListState DWCUtilSettingListState;
typedef struct UnkKeys_020fdb30 UnkKeys_020fdb30;
typedef struct UnkName_020fdb44 UnkName_020fdb44;
typedef struct UnkName_020fdb5c UnkName_020fdb5c;
typedef struct UnkName_020fdb74 UnkName_020fdb74;
typedef struct UnkRec_020fdb00 UnkRec_020fdb00;
typedef struct UnkSub_0212030c UnkSub_0212030c;
typedef struct UnkTab_020fdb34 UnkTab_020fdb34;

struct UnkRec_020fdb00 {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
};

struct UnkTab_020fdb34 {
    u8 v[14];
};

struct UnkName_020fdb74 { char s[0x17]; };

struct UnkName_020fdb44 { char s[0x15]; };

struct UnkName_020fdb5c { char s[0x16]; };

struct UnkSub_0212030c {
    u8 pad0[0x8];
    void *f8;           /* 0x08 */
    u8 padc[0x14 - 0xc];
    void *f14;          /* 0x14 window */
    u32 *f18[5];        /* 0x18 oam */
    u32 *f2c;           /* 0x2c */
    u32 *f30;           /* 0x30 */
    u32 f34;            /* 0x34 */
    u32 f38;            /* 0x38 */
    u8 pad3c[0x43 - 0x3c];
    u8 f43;             /* 0x43 */
    u8 f44;             /* 0x44 */
};

struct UnkKeys_020fdb30 {
    u8 v[4];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kButtonPalettes_util_setting_list[];
extern s8 kTitleDigitPositions_util_setting_list[];
extern u8 kRowToItem_util_setting_list[];
extern u8 kRowBgOffset_util_setting_list[];
extern u8 kItemToRow_util_setting_list[];
extern u8 kButtonImages_util_setting_list[][3];
extern u16 kRowScreenOffset_util_setting_list[];
extern u8 kFixedButtonRects_util_setting_list[][8];
extern UnkRec_020fdb00 kCursorRects_util_setting_list[];
extern UnkKeys_020fdb30 kPressTimerItems_util_setting_list;
extern UnkTab_020fdb34 kItemCursorShape_util_setting_list;
extern const UnkName_020fdb44 data_020fdb44;
extern const UnkName_020fdb5c data_020fdb5c;
extern const UnkName_020fdb74 data_020fdb74;
extern u8 data_0210df3c[];
extern u8 data_0210df50[];
extern u8 data_0210df68[];
extern u8 data_0210df80[];
extern u8 data_0210df94[];
extern char data_0210dfac[];
extern DWCUtilSettingListState sState_util_setting_list;

void DWCUtilSettingList_Init(void);
void DWCUtilSettingList_LoadGraphics(void);
void DWCUtilSettingList_InitCursor(void);
void DWCUtilSettingList_StartFadeIn(void);
void DWCUtilSettingList_WaitFadeIn(void);
void DWCUtilSettingList_Main(void);
void DWCUtilSettingList_HandleInput(void);
BOOL DWCUtilSettingList_HandleTouch(void);
void DWCUtilSettingList_SelectItem(s32 a);
void DWCUtilSettingList_SetAutoIp(u8 a);
void DWCUtilSettingList_SetAutoDns(s32 p0);
void DWCUtilSettingList_HandleScrollBar(void);
void DWCUtilSettingList_BeginClose(void);
void DWCUtilSettingList_StartFadeOut(void);
void DWCUtilSettingList_WaitFadeOut(void);
void DWCUtilSettingList_DrawList(void);
void DWCUtilSettingList_DrawRowText(s32 a, s32 b);
void DWCUtilSettingList_DrawRowButtons(s32 a, s32 b);
BOOL DWCUtilSettingList_IsItemEnabled(s32 a);
void DWCUtilSettingList_SetButtonSprite(s32 a, s32 b, s32 idx);
void DWCUtilSettingList_DrawText(const u8 *s, s32 row);
void DWCUtilSettingList_DrawAddress(const u8 *p, s32 row);
void DWCUtilSettingList_SetSpritePositions(void);
s32 DWCUtilSettingList_GetTouchedItem(void);
s32 DWCUtilSettingList_FindVisibleRow(s32 a);
s32 DWCUtilSettingList_GetRowAt(s32 p0);
void DWCUtilSettingList_ScrollUpTask(void *cb);
void DWCUtilSettingList_ScrollDownTask(void *cb);
void DWCUtilSettingList_VBlankTask(void);
void DWCUtilSettingList_DrawCursor(void);
void DWCUtilSettingList_UpdateCursorItem(void);
void DWCUtilSettingList_SetCursorItem(s32 p0);
void DWCUtilSettingList_MoveCursor(s32 dir);
void DWCUtilSettingList_HighlightButton(void);
void DWCUtilSettingList_PressTimerTask(void);
void DWCUtilSettingList_StartPressTimer(void);
s32 DWCUtilSettingList_AreSettingsValid(void);
void DWCUtilSettingList_WaitMessageResult(void);
void DWCUtilSettingList_WaitMessageClosed(void);
void DWCUtilSettingList_SetIsFromMethodMenu(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_SETTING_LIST_H */
