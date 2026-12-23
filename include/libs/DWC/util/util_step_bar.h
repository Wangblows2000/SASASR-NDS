#ifndef LIBS_DWC_UTIL_UTIL_STEP_BAR_H
#define LIBS_DWC_UTIL_UTIL_STEP_BAR_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkPair_w29 UnkPair_w29;

struct UnkPair_w29 {
    u16 a;
    u16 b;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kCells_util_step_bar[][5];
extern u8 kPalettes_util_step_bar[][5];
extern UnkPair_w29 kPositions_util_step_bar[];
extern u8 kFiles_util_step_bar[];
extern u8 sState_util_step_bar[];
extern u32 *data_02120370;

void DWCUtilStepBar_Create(s32 sel);
void DWCUtilStepBar_SlideInStep1Task(void *task);
void DWCUtilStepBar_SlideInArrow1Task(void *task);
void DWCUtilStepBar_SlideInStep2Task(void *task);
void DWCUtilStepBar_SlideInArrow2Task(void *task);
void DWCUtilStepBar_SlideInStep3Task(void *task);
void DWCUtilStepBar_EndSlideInTask(s32 p0);
void DWCUtilStepBar_Close(void);
void DWCUtilStepBar_SetStep(s32 sel);
s32 DWCUtilStepBar_IsMoving(void);
void DWCUtilStepBar_SlideOutStep3Task(void *task);
void DWCUtilStepBar_SlideOutArrow2Task(void *task);
void DWCUtilStepBar_SlideOutStep2Task(void *task);
void DWCUtilStepBar_SlideOutArrow1Task(void *task);
void DWCUtilStepBar_SlideOutStep1Task(void *task);
s32 DWCUtilStepBar_IsClosed(void);
void DWCUtilStepBar_LoadPicture(s32 p0);
void DWCUtilStepBar_UploadPictureTask(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_STEP_BAR_H */
