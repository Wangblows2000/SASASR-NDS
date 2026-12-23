#ifndef LIBS_DWC_UTIL_UTIL_KEYBOARD_H
#define LIBS_DWC_UTIL_UTIL_KEYBOARD_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/util/util_message.h"

typedef struct AossRequest AossRequest;
typedef struct DWCUtil DWCUtil;
typedef struct DWCUtilAossClient DWCUtilAossClient;
typedef struct DWCUtilChildGameInfo DWCUtilChildGameInfo;
typedef struct DWCUtilChildSender DWCUtilChildSender;
typedef struct DWCUtilKeyboard DWCUtilKeyboard;
typedef struct DWCUtilKeypad DWCUtilKeypad;
typedef struct DWCUtilMessagePool DWCUtilMessagePool;
typedef struct DWCUtilMessages DWCUtilMessages;
typedef union DWCUtilOptions DWCUtilOptions;
typedef struct DWCUtilPos DWCUtilPos;
typedef struct DWCUtilSize DWCUtilSize;
typedef struct DWCUtilTopMenu DWCUtilTopMenu;
typedef struct GXOamAttr GXOamAttr;
typedef struct UnkCnt_0207d77c UnkCnt_0207d77c;
typedef struct UnkPos_0207d480 UnkPos_0207d480;
typedef struct UnkPos_0207d77c UnkPos_0207d77c;
typedef struct UnkStruct_020fd620 UnkStruct_020fd620;
typedef struct UnkStruct_0212027c_DWCUtilKeyboard_Destroy UnkStruct_0212027c_DWCUtilKeyboard_Destroy;

typedef enum DWCUtilLanguage {
    DWC_UTIL_LANGUAGE_JAPANESE = 0,
    DWC_UTIL_LANGUAGE_ENGLISH = 1,
    DWC_UTIL_LANGUAGE_FRENCH = 2,
    DWC_UTIL_LANGUAGE_GERMAN = 3,
    DWC_UTIL_LANGUAGE_ITALIAN = 4,
    DWC_UTIL_LANGUAGE_SPANISH = 5,
    DWC_UTIL_LANGUAGE_KOREAN = 6
} DWCUtilLanguage;

typedef enum DWCUtilHeadline {
    DWC_UTIL_HEADLINE_WIFI = 0,
    DWC_UTIL_HEADLINE_AP = 1,
    DWC_UTIL_HEADLINE_LIST1 = 2,
    DWC_UTIL_HEADLINE_LIST2 = 3,
    DWC_UTIL_HEADLINE_LIST3 = 4,
    DWC_UTIL_HEADLINE_SET1 = 5,
    DWC_UTIL_HEADLINE_SET2 = 6,
    DWC_UTIL_HEADLINE_SET3 = 7,
    DWC_UTIL_HEADLINE_USB = 8,
    DWC_UTIL_HEADLINE_SSID = 9,
    DWC_UTIL_HEADLINE_WEP = 10,
    DWC_UTIL_HEADLINE_IP = 11,
    DWC_UTIL_HEADLINE_MASK = 12,
    DWC_UTIL_HEADLINE_GATEWAY = 13,
    DWC_UTIL_HEADLINE_DNS1 = 14,
    DWC_UTIL_HEADLINE_DNS2 = 15,
    DWC_UTIL_HEADLINE_OPTION = 16,
    DWC_UTIL_HEADLINE_INFO = 17,
    DWC_UTIL_HEADLINE_ERASE = 18,
    DWC_UTIL_HEADLINE_MOVE = 19
} DWCUtilHeadline;

union DWCUtilOptions {
    /* 000 */ u32 word;
    /* 000 */ struct { u32 startMenu : 4; u32 flags : 28; } b;
};

typedef void (*DWCUtilStateFunc)(void);

struct DWCUtil {
    /* 000 */ u8 language;  /* DWCUtilLanguage */
    /* 001 */ u8 isFinished;  /* set by DWCUtil_RequestExit, ends the loop of DWC_StartUtility */
    /* 002 */ u8 pad_2[2];
    /* 004 */ void *work;  /* memory of the caller, 0x40000 bytes, becomes the heap of the utility */
    /* 008 */ DWCUtilOptions options;
    /* 00c */ DWCUtilStateFunc state;  /* called once per frame */
    /* 010 */ s32 stepBarMode;  /* DWC_UTIL_STEP_BAR_ */
    /* 014 */ s32 buttonMode;  /* 1: DWCUtil_ShowButtonBar creates the button bar, 0: keep the present one */
    /* 018 */ s32 sceneArg0;  /* meaning set by the pair of screens, DWCUtil_SetSceneArgs 0207f150 */
    /* 01c */ s32 sceneArg1;
};

struct DWCUtilAossClient {
    /* 000 */ u8 isDone;
    /* 001 */ u8 pad_1[3];
    /* 004 */ AossRequest *request;  /* also visible as data_02120288 */
};

struct DWCUtilChildGameInfo {
    /* 000 */ const char *romFilePath;  /* dwc:/move/child.srl */
    /* 004 */ const u16 *gameName;  /* message 0, set in Start */
    /* 008 */ const u16 *gameIntroduction;  /* message 1, set in Start */
    /* 00c */ const char *iconCharPath;  /* dwc:/move/banner.char */
    /* 010 */ const char *iconPalettePath;  /* dwc:/move/banner.plt */
    /* 014 */ u32 ggid;  /* 0x159 */
    /* 018 */ u8 languageCode;  /* DWCUtil_GetLanguageCode, tells the child program its language */
    /* 019 */ u8 pad_19[3];
};

struct DWCUtilChildSender {
    /* 000 */ u8 mbWork[0x1e280];  /* 0x00000 work memory of the multiboot parent */
    /* 1e280 */ u8 childUser[0x16];  /* 0x1e280 MBUserInfo of child 1 */
    /* 1e296 */ u8 pad_1e296[2];
    /* 1e298 */ void (*callback)(s32 event);  /* 0x1e298 may be null */
    /* 1e29c */ void *task;  /* 0x1e29c */
    /* 1e2a0 */ u8 hasPendingEvent;  /* 0x1e2a0 an event came while callback was null */
    /* 1e2a1 */ u8 isStopping;  /* 0x1e2a1 */
    /* 1e2a2 */ u8 pad_1e2a2[2];
};

struct DWCUtilKeyboard {
    /* 000 */ void *labelCanvases[3][4];  /* key labels, by page and row */
    /* 030 */ GXOamAttr *keys[47];
    /* 0ec */ GXOamAttr *modKeys[4];  /* caps, shift, space, erase */
    /* 0fc */ void *buttons[2];  /* cancel, OK (multi OBJ sprites) */
    /* 104 */ void *labelObjs[4];  /* objects that show the label canvas of each row, shared by the pages */
    /* 114 */ void *cursor;
    /* 118 */ void *task;
    /* 11c */ u8 pressedChar;  /* output of this frame */
    /* 11d */ u8 page;  /* DWC_UTIL_KEYBOARD_PAGE_ */
    /* 11e */ s8 touchedKey;  /* key where the touch began, -1 none */
    /* 11f */ s8 highlightedKey;  /* 0x11f -1 none */
    /* 120 */ s8 previousKey;  /* where the cursor came from, decides the way back in the last row */
    /* 121 */ s8 cursorKey;
    /* 122 */ u8 eraseHoldFrames;  /* repeat at 40, then minus 7 */
    /* 123 */ u8 isEraseEnabled;
    /* 124 */ u8 isTypeEnabled;
    /* 125 */ u8 isEraseErrorPlayed;  /* the error sound of a held B button is played once */
    /* 126 */ u8 pad_126[2];
};

struct DWCUtilKeypad {
    /* 000 */ void *labelCanvases[4];
    /* 010 */ GXOamAttr *keys[10];
    /* 038 */ GXOamAttr *extraKeys[2];  /* erase, next field */
    /* 040 */ void *buttons[2];  /* cancel, OK */
    /* 048 */ void *labelObjs[4];  /* objects that show the label canvas of each row */
    /* 058 */ void *cursor;
    /* 05c */ void *task;
    /* 060 */ u8 pressedCode;  /* output of this frame */
    /* 061 */ s8 touchedKey;
    /* 062 */ s8 highlightedKey;
    /* 063 */ s8 cursorKey;
    /* 064 */ s8 previousKey;
    /* 065 */ u8 eraseHoldFrames;
    /* 066 */ u8 isEraseEnabled;
    /* 067 */ u8 isTypeEnabled;
    /* 068 */ u8 isNextEnabled;
    /* 069 */ u8 isEraseErrorPlayed;
    /* 06a */ u8 pad_6a[2];
};

struct DWCUtilMessagePool {
    /* 000 */ DWCUtilMessages records[8];
    /* 060 */ void *freeList;  /* handle of the pool made from records */
};

struct DWCUtilPos {
    /* 000 */ u16 x;
    /* 002 */ u16 y;
};

struct DWCUtilSize {
    /* 000 */ u16 width;
    /* 002 */ u16 height;
};

struct DWCUtilTopMenu {
    /* 000 */ u8 selection;  /* 0 connection settings, 1 options; kept between visits */
    /* 001 */ u8 pad_1[3];
    /* 004 */ void *highlightPalette;  /* file char/ybBgStep11.ncl.l */
};

typedef void (*DWCUtilGXLoadFunc)(const void *src, u32 offset, u32 size);

struct UnkStruct_0212027c_DWCUtilKeyboard_Destroy {
    u32 f0[3][4];
    void *f30[0x2f];
    void *fec[4];
    u32 ffc[2];
    u32 f104[4];
};

struct UnkPos_0207d77c {
    u16 x;
    u16 y;
};

struct UnkCnt_0207d77c {
    u8 v[5];
};

struct UnkStruct_020fd620 { u16 x0; u16 x2; };

struct UnkPos_0207d480 {
    u16 x;
    u16 y;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kKeyPalettes_util_keyboard[];
extern u8 kButtonPalettes_util_keyboard[];
extern const u8 kButtonCells_util_keyboard[];
extern u8 kButtonCodes_util_keyboard[];
extern const u8 kModKeyCells_util_keyboard[];
extern u8 kButtonSize_util_keyboard[];
extern u8 kKeySize_util_keyboard[];
extern u8 kModKeyCodes_util_keyboard[];
extern UnkPos_0207d77c kButtonPositions_util_keyboard[];
extern UnkPos_0207d77c kModKeyPositions_util_keyboard[];
extern UnkPos_0207d480 kModKeySizes_util_keyboard[];
extern const UnkCnt_0207d77c kRowButtonCounts_util_keyboard;
extern const UnkCnt_0207d77c kRowKeyCounts_util_keyboard;
extern const UnkCnt_0207d77c kRowModKeyCounts_util_keyboard;
extern UnkPos_0207d77c kKeyPositions_util_keyboard[];
extern UnkStruct_020fd620 kCursorPositions_util_keyboard[];
extern UnkStruct_020fd620 data_020fd622[];
extern s8 kNavigation_util_keyboard[][4];
extern u8 *kPageCodes_util_keyboard[];
extern const u16 *kPageLabels_util_keyboard[];
extern s32 kModKeySounds_util_keyboard[];
extern UnkStruct_0212027c_DWCUtilKeyboard_Destroy *sWork_util_keyboard;

void DWCUtilKeyboard_Open(void);
void DWCUtilKeyboard_Close(void);
s32 DWCUtilKeyboard_GetPressedChar(void);
void DWCUtilKeyboard_SetEraseEnabled(s32 p0);
void DWCUtilKeyboard_SetTypeEnabled(s32 p0);
s32 DWCUtilKeyboard_IsOpen(void);
void DWCUtilKeyboard_SlideInRow0(void *task);
void DWCUtilKeyboard_SlideInRow1(void *task);
void DWCUtilKeyboard_SlideInRow2(void *task);
void DWCUtilKeyboard_SlideInRow3(void *task);
void DWCUtilKeyboard_SlideInButtons(void *task);
void DWCUtilKeyboard_Update(void);
void DWCUtilKeyboard_UpdateTouchStart(void);
void DWCUtilKeyboard_UpdateTouchEnd(void);
void DWCUtilKeyboard_ToggleCapsLock(void);
void DWCUtilKeyboard_ToggleShift(void);
void DWCUtilKeyboard_UpdateTouchHold(void);
void DWCUtilKeyboard_SetHighlightedKey(s32 p0);
void DWCUtilKeyboard_UpdateButtons(void);
void DWCUtilKeyboard_SetRowPosition(int page, int row, int y);
void DWCUtilKeyboard_SetPage(int id);
void DWCUtilKeyboard_SetKeyHighlight(int idx, int pal);
void DWCUtilKeyboard_UpdateCursor(void);
void DWCUtilKeyboard_MoveCursor(int dir);
void DWCUtilKeyboard_SlideOutButtons(void *task);
void DWCUtilKeyboard_SlideOutRow3(void *task);
void DWCUtilKeyboard_SlideOutRow2(void *task);
void DWCUtilKeyboard_SlideOutRow1(void *task);
void DWCUtilKeyboard_SlideOutRow0(void *task);
void DWCUtilKeyboard_Destroy(void *task);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_KEYBOARD_H */
