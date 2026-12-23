#ifndef LIBS_DWC_UTIL_UTIL_MESSAGE_BOX_H
#define LIBS_DWC_UTIL_UTIL_MESSAGE_BOX_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkHalf_w29 UnkHalf_w29;
typedef struct UnkPair2_w29 UnkPair2_w29;
typedef struct UnkPos_0208a148 UnkPos_0208a148;
typedef struct UnkPos_0208a254 UnkPos_0208a254;
typedef struct UnkStruct_02120378 UnkStruct_02120378;
typedef struct UnkTab_020fdec4 UnkTab_020fdec4;
typedef struct UnkVal_0208a254 UnkVal_0208a254;

struct UnkStruct_02120378 {
    u32 f0;
    u32 f4;
    u32 f8[3];
    u32 f14;
    u16 f18;
    u8 f1a;
    s8 f1b;
    u8 f1c;
    u8 f1d;
    u8 f1e;
};

struct UnkHalf_w29 {
    u16 v;
    u16 pad;
};

struct UnkPos_0208a148 {
    u8 v[4];
};

struct UnkTab_020fdec4 {
    u8 v[6];
};

struct UnkPos_0208a254 {
    u16 x;
    u16 y;
};

struct UnkVal_0208a254 {
    u16 v;
    u16 pad;
};

struct UnkPair2_w29 {
    u16 a;
    u16 b;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kFrameCells_util_message_box[];
extern u8 kButtonCounts_util_message_box[];
extern u8 kBrightWindow_util_message_box[];
extern u8 kButtonSlots_util_message_box[][2];
extern s8 kKeyResults_util_message_box[][2];
extern s8 data_020fde2b[][2];
extern const u8 kButtonCells_util_message_box[][2];
extern UnkPos_0208a148 kButtonSizes_util_message_box[];
extern const u16 kTextSizes_util_message_box[];
extern const u16 data_020fde54[];
extern UnkPos_0208a254 kBoxPositions_util_message_box[];
extern UnkPair2_w29 data_020fde6c[];
extern const UnkVal_0208a254 kBoxSizes_util_message_box[];
extern UnkVal_0208a254 data_020fde84[];
extern UnkHalf_w29 kButtonPositions_util_message_box[][2];
extern UnkHalf_w29 data_020fde9c[][2];
extern UnkTab_020fdec4 kDimsBrightWindow_util_message_box;
extern UnkStruct_02120378 *sWork_util_message_box;

void DWCUtilMessageBox_Open(s32 a, s32 b, s32 c, s32 d, s32 e);
void DWCUtilMessageBox_Close(void);
s32 DWCUtilMessageBox_GetResult(void);
s32 DWCUtilMessageBox_IsOpen(void);
void DWCUtilMessageBox_DimTask(s32 p0);
void DWCUtilMessageBox_SlideInTask(void *task);
void DWCUtilMessageBox_InputTask(void);
void DWCUtilMessageBox_AutoCloseTask(void *task);
void DWCUtilMessageBox_SetY(s32 y);
void DWCUtilMessageBox_ClipObject(u32 h, s32 lim);
void DWCUtilMessageBox_HighlightButton(s32 i);
void DWCUtilMessageBox_CloseDelayTask(s32 p0);
void DWCUtilMessageBox_SlideOutTask(void *task);
void DWCUtilMessageBox_UndimTask(s32 p0);
void DWCUtilMessageBox_DestroyTask(void *task);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_MESSAGE_BOX_H */
