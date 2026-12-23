#ifndef LIBS_DWC_UTIL_UTIL_AP_LIST_H
#define LIBS_DWC_UTIL_UTIL_AP_LIST_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/util/util_edit_text.h"

typedef struct DWCUtilApEntry DWCUtilApEntry;
typedef struct DWCUtilApListState DWCUtilApListState;
typedef struct DWCUtilApListWork DWCUtilApListWork;
typedef struct DWCUtilCanvas DWCUtilCanvas;
typedef struct DWCUtilTask DWCUtilTask;
typedef struct GXOamAttr GXOamAttr;
typedef struct UnkName_020fd9e0 UnkName_020fd9e0;
typedef struct UnkName_020fd9f8 UnkName_020fd9f8;
typedef struct UnkTab_020fd984 UnkTab_020fd984;

struct DWCUtilApListWork {
    /* 000 */ DWCUtilApEntry *entries;
    /* 004 */ void *backScreen;  /* xb4ApListBack.nsc */
    /* 008 */ void *palette;  /* ybBgStep31.ncl, for the highlight of the search button */
    /* 00c */ DWCUtilCanvas *canvas;  /* text canvas of the main screen */
    /* 010 */ GXOamAttr *securityOam[5];  /* x = b3h */
    /* 024 */ GXOamAttr *signalOam[5];  /* x = d2h */
    /* 038 */ DWCUtilTask *scrollTask;  /* not NULL while a scroll step runs; input is ignored */
    /* 03c */ DWCUtilTask *vblankTask;
    /* 040 */ u16 maxScrollY;  /* (apCount - 4) * 28 */
    /* 042 */ u16 securityTiles[3];
    /* 048 */ u16 signalTiles[4];
    /* 050 */ s8 touchedItem;  /* item where the touch began, -1 none */
    /* 051 */ u8 apCount;
    /* 052 */ u8 selectedAp;  /* index into entries */
    /* 053 */ u8 scrollBarRange;  /* 0, 1f or 37: travel of the scroll bar knob */
    /* 054 */ u8 isAccepted;  /* 1 = entry or search chosen, 0 = back */
    /* 055 */ u8 redrawTimer;  /* redraw every 4 frames while dragging */
    /* 056 */ u8 needsBgUpdate;  /* 56 for VBlankTask */
    /* 057 */ u8 isScrollBarHeld;
    /* 058 */ u8 isScrollBarLimitReported;  /* not allowed sound was played */
    /* 059 */ u8 isKeyLimitReported;  /* same for the keys */
    /* 05a */ u8 pad_5a[2];
};

struct UnkTab_020fd984 {
    u8 v[1];
};

struct UnkName_020fd9f8 {
    char name[0x19];
};

struct UnkName_020fd9e0 {
    char name[0x16];
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkTab_020fd984 kSearchButtonPalette_util_ap_list;
extern u8 kSecurityImages_util_ap_list[];
extern u8 kSignalImages_util_ap_list[];
extern u8 kTouchRects_util_ap_list[5][8];
extern u8 kCursorRects_util_ap_list[];
extern u8 data_020fd9ba[];
extern u8 data_020fd9bc[];
extern UnkName_020fd9e0 data_020fd9e0;
extern UnkName_020fd9f8 data_020fd9f8;
extern u8 kDWCUtilScreenRect[];
extern u8 data_0210ddf4[];
extern DWCUtilApListState sState_util_ap_list;
extern void *data_021202fc;

void DWCUtilApList_Init(void);
void DWCUtilApList_LoadGraphics(void);
void DWCUtilApList_InitScrollBar(void);
void DWCUtilApList_InitSprites(void);
void DWCUtilApList_StartFadeIn(void);
void DWCUtilApList_WaitFadeIn(void);
void DWCUtilApList_WaitButtonsOpen(void);
void DWCUtilApList_Main(void);
void DWCUtilApList_HandleInput(void);
void DWCUtilApList_HandleScrollBar(void);
void DWCUtilApList_CheckResult(void);
void DWCUtilApList_BeginClose(void);
void DWCUtilApList_StartFadeOut(void);
void DWCUtilApList_WaitFadeOut(void);
void DWCUtilApList_DrawList(void);
void DWCUtilApList_DrawName(s32 idx, s32 row);
void DWCUtilApList_SetRowIcons(s32 idx, s32 slot);
void DWCUtilApList_SetIconPositions(void);
void DWCUtilApList_ScrollUpTask(void *task);
void DWCUtilApList_ScrollDownTask(void *task);
void DWCUtilApList_VBlankTask(void);
void DWCUtilApList_DrawCursor(void);
void DWCUtilApList_MoveCursor(s32 dir);
void DWCUtilApList_StartScrollUp(void);
void DWCUtilApList_StartScrollDown(void);
void DWCUtilApList_HighlightSearchButton(void);
void DWCUtilApList_WaitMessageResult(void);
void DWCUtilApList_WaitMessageClosed(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_AP_LIST_H */
