#ifndef LIBS_DWC_UTIL_UTIL_OPT_MENU_H
#define LIBS_DWC_UTIL_UTIL_OPT_MENU_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/util/util_scroll_bar.h"

typedef struct DWCUtilMoveConfirmWork DWCUtilMoveConfirmWork;
typedef struct DWCUtilMoveFailedWork DWCUtilMoveFailedWork;
typedef struct DWCUtilOptMenuWork DWCUtilOptMenuWork;
typedef struct DWCUtilRect DWCUtilRect;
typedef struct GXOamAttr GXOamAttr;
typedef struct Rect16 Rect16;
typedef struct UnkName16_0208044c UnkName16_0208044c;
typedef struct UnkName17_0208044c UnkName17_0208044c;

typedef enum DWCUtilOptItem {
    DWC_UTIL_OPT_INFO = 0,
    DWC_UTIL_OPT_ERASE = 1,
    DWC_UTIL_OPT_MOVE = 2,
    DWC_UTIL_OPT_COUNT = 3
} DWCUtilOptItem;

typedef enum DWCUtilMoveResult {
    DWC_UTIL_MOVE_FAILED = 0,
    DWC_UTIL_MOVE_DONE = 1,
    DWC_UTIL_MOVE_CANCELLED = 2
} DWCUtilMoveResult;

typedef enum DWCUtilMultibootEvent {
    DWC_UTIL_MB_EVENT_CHILD_ENTERED = 0,
    DWC_UTIL_MB_EVENT_CHILD_LEFT = 1,
    DWC_UTIL_MB_EVENT_COMPLETE = 2,
    DWC_UTIL_MB_EVENT_CANCELLED = 3,
    DWC_UTIL_MB_EVENT_FAILED = 4
} DWCUtilMultibootEvent;

struct DWCUtilMoveConfirmWork {
    /* 000 */ u8 hasEvent;  /* set by the multiboot callback while the question is open: the other DS is gone */
    /* 001 */ u8 isAccepted;  /* 1: transfer accepted in the message box */
};

struct DWCUtilMoveFailedWork {
    /* 000 */ u8 isTopTextRedrawn;  /* result of DWCUtil_DrawTopMessage: the top window was empty and got new text, so the top screen must fade in */
    /* 001 */ u8 isRetry;  /* 1: try the transfer again */
};

struct DWCUtilOptMenuWork {
    /* 000 */ u8 selection;  /* DWCUtilOptItem; kept between visits */
    /* 001 */ u8 isDecided;  /* 1: item chosen, open its screen; 0: go back to the main menu */
    /* 002 */ u8 pad_2[2];
    /* 004 */ void *highlightPalette;  /* file char/ybBgOption1.ncl.l; source of the highlight row, freed on exit */
    /* 008 */ GXOamAttr *icon;  /* object from cell 0x5b, at x 224, y 132, priority 3 */
};

struct DWCUtilRect {
    /* 000 */ u16 left;
    /* 002 */ u16 top;
    /* 004 */ u16 right;  /* inclusive */
    /* 006 */ u16 bottom;  /* inclusive */
};

typedef void (*DWCUtilMultibootCallback)(s32 event);

struct UnkName16_0208044c {
    char s[0x16];
};

struct UnkName17_0208044c {
    char s[0x17];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kItemPaletteRow_util_opt_menu[];
extern Rect16 kItemTouchRects_util_opt_menu[];
extern u8 kItemCursorRects_util_opt_menu[];
extern u8 data_020fd93e[];
extern u8 data_020fd940[];
extern u8 data_020fd942[];
extern UnkName16_0208044c data_020fd954;
extern UnkName17_0208044c data_020fd96c;
extern char data_0210dcf4[];
extern char data_0210dd0c[];
extern u8 sWork_util_opt_menu[];

void DWCUtilOptMenu_Init(void);
void DWCUtilOptMenu_LoadGraphics(void);
void DWCUtilOptMenu_StartFadeIn(void);
void DWCUtilOptMenu_WaitFadeIn(void);
void DWCUtilOptMenu_WaitButtonsOpen(void);
void DWCUtilOptMenu_Main(void);
void DWCUtilOptMenu_HandleInput(void);
void DWCUtilOptMenu_unk_02080684(void);
void DWCUtilOptMenu_CheckResult(void);
void DWCUtilOptMenu_BeginClose(void);
void DWCUtilOptMenu_StartFadeOut(void);
void DWCUtilOptMenu_WaitFadeOut(void);
void DWCUtilOptMenu_MoveSelection(s32 p0);
void DWCUtilOptMenu_HighlightSelectedItem(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_OPT_MENU_H */
