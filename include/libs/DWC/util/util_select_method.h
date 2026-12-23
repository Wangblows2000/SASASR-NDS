#ifndef LIBS_DWC_UTIL_UTIL_SELECT_METHOD_H
#define LIBS_DWC_UTIL_UTIL_SELECT_METHOD_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/util/util_scroll_bar.h"

typedef struct DWCUtilSelectMethodWork DWCUtilSelectMethodWork;
typedef struct Rect16 Rect16;
typedef struct UnkEnt_020fdcc4 UnkEnt_020fdcc4;
typedef struct UnkName_020fdc6c UnkName_020fdc6c;
typedef struct UnkTab4_020fdc40 UnkTab4_020fdc40;
typedef struct W62RectField W62RectField;

struct DWCUtilSelectMethodWork {
    /* 000 */ s8 lowerItem;  /* last item of the lower row, target of table value -2; never 0 */
    /* 001 */ s8 item;  /* DWCUtilMethod under the cursor; kept between visits */
    /* 002 */ u8 isDecided;  /* 1 = OK, 0 = back to the connection list */
    /* 003 */ u8 pad_3;
    /* 004 */ void *highlightPalette;  /* ybBgStep21.ncl, freed with DWCUtilFile_Unload */
};

struct W62RectField {
    u16 v;
    u16 pad[3];
};

struct UnkTab4_020fdc40 {
    u8 v[4];
};

struct UnkName_020fdc6c {
    u8 v[0x16];
};

struct UnkEnt_020fdcc4 {
    u16 v[4];
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkTab4_020fdc40 kPaletteRow_util_select_method;
extern s8 kSlotDigitPos_util_select_method[];
extern s8 kCursorMoves_util_select_method[][4][4];
extern UnkName_020fdc6c data_020fdc6c;
extern Rect16 kItemTouchRects_util_select_method[][4];
extern UnkEnt_020fdcc4 kItemCursorRects_util_select_method[][4];
extern UnkEnt_020fdcc4 data_020fdcc6[][4];
extern UnkEnt_020fdcc4 data_020fdcc8[][4];
extern UnkEnt_020fdcc4 data_020fdcca[][4];
extern u8 data_0210e134[];
extern u8 data_0210e14c[];
extern u8 data_0210e164[];
extern DWCUtilSelectMethodWork sWork_util_select_method;

void DWCUtilSelectMethod_Init(void);
void DWCUtilSelectMethod_LoadGraphics(void);
void DWCUtilSelectMethod_StartFadeIn(void);
void DWCUtilSelectMethod_WaitFadeIn(void);
void DWCUtilSelectMethod_WaitButtonsOpen(void);
void DWCUtilSelectMethod_Main(void);
void DWCUtilSelectMethod_HandleInput(void);
void DWCUtilSelectMethod_unk_02087018(void);
void DWCUtilSelectMethod_CheckResult(void);
void DWCUtilSelectMethod_BeginClose(void);
void DWCUtilSelectMethod_StartFadeOut(void);
void DWCUtilSelectMethod_WaitFadeOut(void);
void DWCUtilSelectMethod_MoveCursor(s32 col);
void DWCUtilSelectMethod_HighlightSelection(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_SELECT_METHOD_H */
