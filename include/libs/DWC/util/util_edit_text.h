#ifndef LIBS_DWC_UTIL_UTIL_EDIT_TEXT_H
#define LIBS_DWC_UTIL_UTIL_EDIT_TEXT_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCUtilApListState DWCUtilApListState;
typedef struct DWCUtilApListWork DWCUtilApListWork;
typedef struct DWCUtilArea DWCUtilArea;
typedef struct DWCUtilCanvas DWCUtilCanvas;
typedef struct DWCUtilEditAddrWork DWCUtilEditAddrWork;
typedef struct DWCUtilEditTextWork DWCUtilEditTextWork;
typedef struct DWCUtilGlyph DWCUtilGlyph;
typedef struct DWCUtilSettingListState DWCUtilSettingListState;
typedef struct DWCUtilSettingListWork DWCUtilSettingListWork;
typedef struct DWCUtilTask DWCUtilTask;
typedef struct GXOamAttr GXOamAttr;
typedef struct UnkTab_020fda14 UnkTab_020fda14;
typedef struct UnkTab_020fda30 UnkTab_020fda30;
typedef struct UnkTab_0210de0c UnkTab_0210de0c;

#define AP_LIST_ROW_HEIGHT 0x1c
#define AP_LIST_ITEM_SEARCH 4                /* items 0..3 = visible rows, 4 = button above the list, leads to the scan screen */
#define SETTINGS_ROW_HEIGHT  0x1d
#define SETTINGS_MAX_SCROLL  0x91            /* 5 rows, 9 rows with 4 visible */
#define SETTINGS_BAR_RANGE   0x37

typedef enum DWCUtilMoveWaitResult {
    MOVE_WAIT_CANCELLED = 0,
    MOVE_WAIT_CONNECTED = 1,
    MOVE_WAIT_ERROR = 2
} DWCUtilMoveWaitResult;

typedef enum DWCUtilEditResult {
    EDIT_CANCELLED = 0,
    EDIT_ACCEPTED = 1,
    EDIT_INVALID = 2
} DWCUtilEditResult;

typedef enum DWCUtilAddrField {
    ADDR_IP = 0,
    ADDR_NETMASK = 1,
    ADDR_GATEWAY = 2,
    ADDR_DNS1 = 3,
    ADDR_DNS2 = 4
} DWCUtilAddrField;

typedef enum DWCUtilSettingListItem {
    SETTINGS_ITEM_SSID = 0,
    SETTINGS_ITEM_WEP_KEY = 1,
    SETTINGS_ITEM_AUTO_IP_YES = 2,
    SETTINGS_ITEM_AUTO_IP_NO = 3,
    SETTINGS_ITEM_IP = 4,
    SETTINGS_ITEM_NETMASK = 5,
    SETTINGS_ITEM_GATEWAY = 6,
    SETTINGS_ITEM_AUTO_DNS_YES = 7,
    SETTINGS_ITEM_AUTO_DNS_NO = 8,
    SETTINGS_ITEM_DNS1 = 9,
    SETTINGS_ITEM_DNS2 = 10,
    SETTINGS_ITEM_TEST = 11,
    SETTINGS_ITEM_SAVE = 12,
    SETTINGS_ITEM_BACK = 13,
    SETTINGS_ITEM_NONE = 14
} DWCUtilSettingListItem;

typedef enum DWCUtilSettingListRow {
    SETTINGS_ROW_SSID = 0,
    SETTINGS_ROW_WEP_KEY = 1,
    SETTINGS_ROW_AUTO_IP = 2,
    SETTINGS_ROW_IP = 3,
    SETTINGS_ROW_NETMASK = 4,
    SETTINGS_ROW_GATEWAY = 5,
    SETTINGS_ROW_AUTO_DNS = 6,
    SETTINGS_ROW_DNS1 = 7,
    SETTINGS_ROW_DNS2 = 8
} DWCUtilSettingListRow;

typedef enum DWCUtilSettingListButton {
    SETTINGS_BUTTON_EDIT = 0,
    SETTINGS_BUTTON_YES_ON = 1,
    SETTINGS_BUTTON_YES_OFF = 2,
    SETTINGS_BUTTON_NO_ON = 3,
    SETTINGS_BUTTON_NO_OFF = 4
} DWCUtilSettingListButton;

typedef enum DWCUtilButtonState {
    BUTTON_NORMAL = 0,
    BUTTON_PRESSED = 1,
    BUTTON_DISABLED = 2
} DWCUtilButtonState;

struct DWCUtilApListState {
    /* 000 */ u8 cursorItem;  /* 0..4 */
    /* 001 */ u8 pad_1;
    /* 002 */ u16 scrollY;  /* 0..maxScrollY; kept when the user comes back from the key editor */
    /* 004 */ DWCUtilApListWork *work;  /* symbol data_021202fc */
};

struct DWCUtilArea {
    /* 000 */ u16 x;
    /* 002 */ u16 y;
    /* 004 */ u16 w;
    /* 006 */ u16 h;
};

struct DWCUtilEditAddrWork {
    /* 000 */ DWCUtilCanvas *canvas;
    /* 004 */ GXOamAttr *cursorOam;  /* image 3f */
    /* 008 */ u8 digits[4][3];  /* ASCII, right aligned, 0 or space = empty */
    /* 014 */ u8 octet;  /* number being edited, 0..3 */
    /* 015 */ u8 result;  /* DWCUtilEditResult */
    /* 016 */ u8 pad_16[2];
};

struct DWCUtilEditTextWork {
    /* 000 */ DWCUtilCanvas *canvas;
    /* 004 */ GXOamAttr *cursorOam;  /* image 3e */
    /* 008 */ u8 text[0x21];
    /* 029 */ u8 length;  /* 0..20h */
    /* 02a */ u8 result;  /* DWCUtilEditResult */
    /* 02b */ u8 pad_2b;
};

struct DWCUtilGlyph {
    /* 000 */ u16 ch;
    /* 002 */ u16 terminator;
    /* 004 */ DWCUtilArea area;
};

struct DWCUtilSettingListState {
    /* 000 */ u8 cursorItem;  /* DWCUtilSettingListItem */
    /* 001 */ u8 isFromMethodMenu;  /* title 45 and back to the method menu, else title 30 and the connection list */
    /* 002 */ u8 cursorRow;  /* visible position 0..3 */
    /* 003 */ u8 pad_3;
    /* 004 */ u16 scrollY;  /* 0..91h */
    /* 006 */ u8 pad_6[2];
    /* 008 */ DWCUtilSettingListWork *work;  /* symbol data_02120314 */
};

struct DWCUtilSettingListWork {
    /* 000 */ DWCUtilTask *pressTimerTask;  /* main queue */
    /* 004 */ u8 pressTimers[4];  /* items 2, 3, 7, 8; 14h frames */
    /* 008 */ void *backScreen;  /* jb3ListBack.nsc */
    /* 00c */ void *palette;  /* ybBgStep2.ncl, restored after the error box */
    /* 010 */ void *highlightPalette;  /* ybBgStep21.ncl */
    /* 014 */ DWCUtilCanvas *canvas;
    /* 018 */ GXOamAttr *rowOam[5];  /* edit or no button per visible row */
    /* 02c */ GXOamAttr *autoIpYesOam;  /* yes button of row 2 */
    /* 030 */ GXOamAttr *autoDnsYesOam;  /* yes button of row 6 */
    /* 034 */ GXOamAttr *typeOam;  /* image 50 (AOSS) or 51 (Rakuraku) beside row 0, or NULL */
    /* 038 */ DWCUtilTask *scrollTask;
    /* 03c */ DWCUtilTask *vblankTask;
    /* 040 */ u8 selectedItem;  /* DWCUtilSettingListItem, read by WaitFadeOut */
    /* 041 */ u8 redrawTimer;
    /* 042 */ u8 lastFixedItem;  /* c or d, target of down from the last row */
    /* 043 */ u8 wantsAutoDns;  /* user's choice, restored when automatic IP is switched on again */
    /* 044 */ u8 needsBgUpdate;
    /* 045 */ u8 isScrollBarHeld;
    /* 046 */ u8 isScrollBarLimitReported;
    /* 047 */ u8 isKeyLimitReported;
};

struct UnkTab_020fda14 {
    u8 v[2];
};

struct UnkTab_0210de0c {
    void (*fn[2])(u8 *);
};

struct UnkTab_020fda30 {
    s32 v[2];
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkTab_020fda14 kTitles_util_edit_text;
extern u8 kCursorRowY_util_edit_text[];
extern u8 kColumnX_util_edit_text[];
extern UnkTab_020fda30 kConfirmMessages_util_edit_text;
extern UnkTab_0210de0c kSetters_util_edit_text;
extern u8 data_0210de14[];
extern u8 data_0210de28[];
extern u8 data_0210de40[];
extern u8 data_0210de58[];
extern u8 data_0210de6c[];
extern DWCUtilEditTextWork *sWork_util_edit_text;

void DWCUtilEditText_Init(void);
void DWCUtilEditText_LoadGraphics(void);
void DWCUtilEditText_StartFadeIn(void);
void DWCUtilEditText_OpenKeyboard(void);
void DWCUtilEditText_WaitKeyboardOpen(void);
void DWCUtilEditText_Main(void);
void DWCUtilEditText_HandleKey(void);
void DWCUtilEditText_unk_02082e60(void);
void DWCUtilEditText_BeginClose(void);
void DWCUtilEditText_CloseKeyboard(void);
void DWCUtilEditText_WaitKeyboardClosed(void);
void DWCUtilEditText_Exit(void);
void DWCUtilEditText_DrawText(void);
void DWCUtilEditText_SetCursorPosition(void);
void DWCUtilEditText_WaitConfirmResult(void);
void DWCUtilEditText_WaitConfirmClosed(void);
BOOL DWCUtilEditText_IsTextValid(void);
void DWCUtilEditText_WaitMessageResult(void);
void DWCUtilEditText_WaitMessageClosed(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_EDIT_TEXT_H */
