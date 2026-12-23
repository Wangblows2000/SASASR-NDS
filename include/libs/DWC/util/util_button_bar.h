#ifndef LIBS_DWC_UTIL_UTIL_BUTTON_BAR_H
#define LIBS_DWC_UTIL_UTIL_BUTTON_BAR_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCUtilButtonBar DWCUtilButtonBar;
typedef struct UnkPos_020fd47c UnkPos_020fd47c;

struct DWCUtilButtonBar {
    /* 000 */ void *buttons[2];  /* multi OAM objects */
    /* 008 */ void *background;  /* cell 1; its y is the y of the bar */
    /* 00c */ void *task;  /* slide in, wait, input, slide out, destroy */
    /* 010 */ void *releaseTask;  /* exists for 16 frames after a press */
    /* 014 */ u16 timer;  /* frames, used by the wait and release tasks */
    /* 016 */ s8 pressed;
    /* 017 */ u8 kind;  /* 0 to 6, index of the kDWCUtilButton tables */
    /* 018 */ u8 isInputDisabled;
    /* 019 */ u8 isClosing;
};

struct UnkPos_020fd47c {
    u16 x;
    u16 y;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kDWCUtilButtonSize[];
extern u8 kDWCUtilButtonCounts[];
extern UnkPos_020fd47c kDWCUtilButtonPositions[];
extern UnkPos_020fd47c data_020fd47e[];
extern u8 kDWCUtilButtonCells[][2];
extern u8 kDWCUtilButtonSlots[][2];
extern DWCUtilButtonBar *sWork_util_button_bar;

void DWCUtilButtonBar_Create(int idx);
void DWCUtilButtonBar_Close(void);
s32 DWCUtilButtonBar_GetPressed(void);
void DWCUtilButtonBar_Press(s32 p0);
void DWCUtilButtonBar_SetPressed(s32 p0);
s32 DWCUtilButtonBar_IsClosed(void);
void DWCUtilButtonBar_EnableInput(void);
void DWCUtilButtonBar_DisableInput(void);
void DWCUtilButtonBar_SetY(int y);
void DWCUtilButtonBar_TaskSlideIn(void *task);
void DWCUtilButtonBar_TaskWait(void *task);
void DWCUtilButtonBar_TaskInput(void);
void DWCUtilButtonBar_TaskSlideOut(void *task);
void DWCUtilButtonBar_TaskDestroy(void *task);
void DWCUtilButtonBar_TaskRelease(void *task);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_BUTTON_BAR_H */
