#ifndef LIBS_DWC_UTIL_UTIL_KEYPAD_H
#define LIBS_DWC_UTIL_UTIL_KEYPAD_H

#include <nitro/types.h>
#include "base.h"

typedef struct B5_0207e7a8 B5_0207e7a8;
typedef struct OamAttr_r1 OamAttr_r1;
typedef struct OamAttr_w179 OamAttr_w179;
typedef struct Pos_0207e7a8 Pos_0207e7a8;
typedef struct UnkRect3_0207def4 UnkRect3_0207def4;
typedef struct UnkStruct_020fd844 UnkStruct_020fd844;
typedef struct UnkStruct_02120280_DWCUtilKeypad_UpdateButtons UnkStruct_02120280_DWCUtilKeypad_UpdateButtons;

struct OamAttr_r1 { u32 attr01; u16 attr2; u16 affine; };

struct OamAttr_w179 { u32 attr01; u16 attr2; u16 affine; };

struct UnkRect3_0207def4 {
    u16 v[3];
};

struct B5_0207e7a8 { u8 v[5]; };

struct Pos_0207e7a8 { u16 x; u16 y; };

struct UnkStruct_02120280_DWCUtilKeypad_UpdateButtons {
    u8 pad0[0x60];
    u8 x60;
    s8 x61;
    u8 pad62;
    s8 x63;
    u8 pad64[2];
    u8 x66;
    u8 x67;
    u8 x68;
    u8 x69;
};

struct UnkStruct_020fd844 { u16 x0; u16 x2; };

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kButtonPalettes_util_keypad[];
extern const u8 kExtraKeyCells_util_keypad[];
extern const u8 kButtonCells_util_keypad[];
extern u8 kKeyPalettes_util_keypad[];
extern u8 kButtonCodes_util_keypad[];
extern u8 kExtraKeyCodes_util_keypad[];
extern u8 kKeySize_util_keypad[];
extern u8 kExtraKeySize_util_keypad[];
extern u8 kButtonSize_util_keypad[];
extern Pos_0207e7a8 kExtraKeyPositions_util_keypad[];
extern Pos_0207e7a8 kButtonPositions_util_keypad[];
extern u8 kKeyCodes_util_keypad[];
extern const u16 kKeyLabels_util_keypad[];
extern const Pos_0207e7a8 kKeyPositions_util_keypad[];
extern UnkStruct_020fd844 kCursorPositions_util_keypad[];
extern UnkStruct_020fd844 data_020fd846[];
extern s8 kNavigation_util_keypad[][4];
extern B5_0207e7a8 kRowButtonCounts_util_keypad;
extern B5_0207e7a8 kRowKeyCounts_util_keypad;
extern B5_0207e7a8 kRowExtraKeyCounts_util_keypad;
extern const UnkRect3_0207def4 data_020fd8cc;
extern UnkStruct_02120280_DWCUtilKeypad_UpdateButtons *sWork_util_keypad;

void DWCUtilKeypad_Open(void);
void DWCUtilKeypad_Close(void);
s32 DWCUtilKeypad_GetPressedCode(void);
void DWCUtilKeypad_SetEraseEnabled(s32 p0);
void DWCUtilKeypad_SetTypeEnabled(s32 p0);
void DWCUtilKeypad_SetNextEnabled(s32 p0);
s32 DWCUtilKeypad_IsOpen(void);
void DWCUtilKeypad_SlideInRow0(void *task);
void DWCUtilKeypad_SlideInRow1(void *task);
void DWCUtilKeypad_SlideInRow2(void *task);
void DWCUtilKeypad_SlideInRow3(void *task);
void DWCUtilKeypad_SlideInButtons(void *task);
void DWCUtilKeypad_Update(void);
void DWCUtilKeypad_UpdateTouchStart(void);
void DWCUtilKeypad_UpdateTouchEnd(void);
void DWCUtilKeypad_UpdateTouchHold(void);
void DWCUtilKeypad_SetHighlightedKey(s32 p0);
void DWCUtilKeypad_UpdateButtons(void);
void DWCUtilKeypad_SetRowPosition(int idx, int y);
void DWCUtilKeypad_SetKeyHighlight(int idx, int pal);
void DWCUtilKeypad_UpdateCursor(void);
void DWCUtilKeypad_MoveCursor(int dir);
void DWCUtilKeypad_SlideOutButtons(void *task);
void DWCUtilKeypad_SlideOutRow3(void *task);
void DWCUtilKeypad_SlideOutRow2(void *task);
void DWCUtilKeypad_SlideOutRow1(void *task);
void DWCUtilKeypad_SlideOutRow0(void *task);
void DWCUtilKeypad_Destroy(void *task);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_KEYPAD_H */
