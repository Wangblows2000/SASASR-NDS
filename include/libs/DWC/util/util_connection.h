#ifndef LIBS_DWC_UTIL_UTIL_CONNECTION_H
#define LIBS_DWC_UTIL_UTIL_CONNECTION_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/util/util_keyboard.h"
#include "libs/DWC/util/util_scroll_bar.h"

typedef struct ApSearchState ApSearchState;
typedef struct ConnectionState ConnectionState;
typedef struct ConnectionWork ConnectionWork;
typedef struct DWCUtilPos DWCUtilPos;
typedef struct OamObj OamObj;
typedef struct Rect16 Rect16;
typedef struct UnkName_020fdc28 UnkName_020fdc28;
typedef struct UnkTab4_02086c9c UnkTab4_02086c9c;
typedef struct WfcApEntry WfcApEntry;
typedef struct WfcSettingsSlot WfcSettingsSlot;

#define LID_CLOSED_MASK 0x8000                   /* u16 at DSSHARED(0x02ffffa8) (HW_BUTTON_XY_BUF) */
#define CELL_ERASE_BUTTON 0x11
#define CELL_ERASE_BUTTON_PRESSED 0x32
#define CELL_ICON_EMPTY 0x56

typedef enum DWCUtilButtonResult {
    BUTTON_RESULT_OPENING = -2,
    BUTTON_RESULT_NONE = -1,
    BUTTON_RESULT_CANCEL = 0,
    BUTTON_RESULT_OK = 1
} DWCUtilButtonResult;

typedef enum DWCUtilScreenId {
    SCREEN_MAIN = 1,
    SCREEN_SUB = 2
} DWCUtilScreenId;

typedef enum DWCUtilSound {
    SOUND_DECIDE = 6,
    SOUND_CANCEL = 7,
    SOUND_CURSOR = 8,
    SOUND_NOT_ALLOWED = 9,
    SOUND_SEARCH_LOOP = 10,
    SOUND_WAIT_LOOP = 11,
    SOUND_ERASED = 14,
    SOUND_FOUND = 15,
    SOUND_SUCCESS = 16,
    SOUND_FAILURE = 18
} DWCUtilSound;

typedef enum DWCUtilMessage {
    MSG_RAKURAKU_FAILED = 13,
    MSG_SECURITY_NOT_SUPPORTED = 14,
    MSG_NO_AP_IN_RANGE = 15,
    MSG_RAKURAKU_WAIT = 36,
    MSG_RAKURAKU_PUSH1 = 37,
    MSG_RAKURAKU_DONE = 38,
    MSG_RAKURAKU_PUSH2 = 42,
    MSG_CONNECTION_TITLE = 47,
    MSG_AP_SEARCHING = 51,
    MSG_RAKURAKU_TITLE = 55,
    MSG_SETTINGS_SAVED = 68,
    MSG_ERASE_CONNECTION = 70
} DWCUtilMessage;

typedef enum DWCUtilRakuRakuProgress {
    RAKURAKU_BUSY = 0,
    RAKURAKU_WAIT_PUSH1 = 1,
    RAKURAKU_WAIT_PUSH2 = 2,
    RAKURAKU_RECEIVED = 3,
    RAKURAKU_FAILED = 4,
    RAKURAKU_SECURITY_NOT_SUPPORTED = 5
} DWCUtilRakuRakuProgress;

typedef enum DWCUtilKey {
    KEY_A = 1,
    KEY_B = 2,
    KEY_RIGHT = 16,
    KEY_LEFT = 32,
    KEY_UP = 64,
    KEY_DOWN = 128
} DWCUtilKey;

typedef enum ApSearchResult {
    AP_SEARCH_CANCELLED = 0,
    AP_SEARCH_FOUND = 1,
    AP_SEARCH_NONE = 2,
    AP_SEARCH_SECURITY_NOT_SUPPORTED = 3
} ApSearchResult;

typedef enum ConnectionItem {
    ITEM_CONNECTION_1 = 0,
    ITEM_CONNECTION_2 = 1,
    ITEM_CONNECTION_3 = 2,
    ITEM_USB_CONNECTOR = 3,
    ITEM_ERASE_1 = 4,
    ITEM_ERASE_2 = 5,
    ITEM_ERASE_3 = 6
} ConnectionItem;

typedef enum ConnectionExit {
    EXIT_NONE = 0,
    EXIT_ITEM_CHOSEN = 1,
    EXIT_BACK = 2
} ConnectionExit;

typedef enum ConnectionDir {
    DIR_LEFT = 0,
    DIR_UP = 1,
    DIR_RIGHT = 2,
    DIR_DOWN = 3
} ConnectionDir;

typedef enum WfcSlotType {
    WFC_SLOT_NORMAL = 0,
    WFC_SLOT_AOSS = 1,
    WFC_SLOT_RAKURAKU = 2,
    WFC_SLOT_EMPTY = 255
} WfcSlotType;

struct ApSearchState {
    /* 000 */ u8 result;  /* enum ApSearchResult */
    /* 001 */ u8 pad_1;
    /* 002 */ u16 timer;  /* 0x2 frames, the list is read at 300 */
};

struct ConnectionState {
    /* 000 */ u8 item;  /* enum ConnectionItem; keeps its value when the screen is opened again */
    /* 001 */ u8 pad_1[3];
    /* 004 */ ConnectionWork *work;  /* (same address as data_02120330) */
};

struct ConnectionWork {
    /* 000 */ void *highlightPalette;  /* content of char/ybBgStep11.ncl.l */
    /* 004 */ OamObj *icons[3];  /* icon of each connection */
    /* 010 */ OamObj *eraseButtons[3];  /* NULL when the connection is not set */
    /* 01c */ u8 column;  /* last column 0-2, used when leaving the USB connector item */
    /* 01d */ u8 exitReason;  /* enum ConnectionExit */
    /* 01e */ u8 pad_1e[2];
};

struct WfcApEntry {
    /* 000 */ u8 ssid[0x20];  /* (seg34) */
    /* 020 */ u8 bssid[6];  /* all zero = unused entry (DWCUtilApScan_GetResults) */
    /* 026 */ u16 signalLevel;  /* (seg34) */
    /* 028 */ u8 security;  /* 0 open, 1 WEP, 2 not supported */
    /* 029 */ u8 pad_29;
};

struct WfcSettingsSlot {
    /* 000 */ u8 unk_0[0xe7];
    /* 0e7 */ u8 type;  /* enum WfcSlotType */
    /* 0e8 */ u8 unk_e8[0xf4 - 0xe8];
    /* 0f4 */ u8 slotIndex;  /* slot being edited, valid in slot 4 */
    /* 0f5 */ u8 unk_f5[0x100 - 0xf5];
};

struct UnkTab4_02086c9c {
    u8 v[4];
};

struct UnkName_020fdc28 {
    u8 v[0x16];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kIconCells_util_connection[];
extern const s8 kEraseDigitPos_util_connection[];
extern DWCUtilPos kIconPos_util_connection[];
extern DWCUtilPos data_020fdb9a[];
extern Rect16 kItemRects_util_connection[];
extern u8 kCursorRects_util_connection[];
extern u8 data_020fdbea[];
extern u8 data_020fdbec[];
extern u8 data_020fdbee[];
extern UnkTab4_02086c9c kHighlightRows_util_connection;
extern UnkTab4_02086c9c kIconPalettes_util_connection;
extern UnkName_020fdc28 data_020fdc28;
extern u8 data_0210e0c4[];
extern u8 data_0210e0d8[];
extern u8 data_0210e0f0[];
extern u8 data_0210e108[];
extern u8 data_0210e11c[];
extern ConnectionState sState_util_connection;
extern ConnectionWork *data_02120330;

void DWCUtilConnection_Init(void);
void DWCUtilConnection_LoadGraphics(void);
void DWCUtilConnection_CreateIcons(void);
void DWCUtilConnection_StartFadeIn(void);
void DWCUtilConnection_WaitFadeIn(void);
void DWCUtilConnection_WaitButtonsOpen(void);
void DWCUtilConnection_Main(void);
void DWCUtilConnection_HandleInput(void);
void DWCUtilConnection_unk_020867a8(void);
void DWCUtilConnection_CheckResult(void);
void DWCUtilConnection_BeginClose(void);
void DWCUtilConnection_StartFadeOut(void);
void DWCUtilConnection_WaitFadeOut(void);
void DWCUtilConnection_UpdateCursor(void);
void DWCUtilConnection_MoveCursor(s32 dir);
void DWCUtilConnection_ShowErasePressed(void);
void DWCUtilConnection_WaitEraseResult(void);
void DWCUtilConnection_WaitMessageClosed(void);
void DWCUtilConnection_HighlightSelection(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_CONNECTION_H */
