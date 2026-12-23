#ifndef LIBS_DWC_UTIL_UTIL_AOSS_H
#define LIBS_DWC_UTIL_UTIL_AOSS_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCUtilAossWork DWCUtilAossWork;
typedef struct DWCUtilTask DWCUtilTask;

struct DWCUtilAossWork {
    /* 000 */ u8 isSuccess;
    /* 001 */ u8 pad_1;
    /* 002 */ u16 timer;  /* 02 frames after success, up to 438h */
    /* 004 */ DWCUtilTask *vblankTask;  /* NULL = request over, cancel no longer possible */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210dd9c[];
extern u8 data_0210ddb4[];
extern u8 data_0210ddcc[];
extern u8 sWork_util_aoss[];

s32 DWCUtilAoss_IsLidClosed(void);
void DWCUtilAoss_Init(void);
void DWCUtilAoss_LoadGraphics(void);
void DWCUtilAoss_StartFadeIn(void);
void DWCUtilAoss_WaitFadeIn(void);
void DWCUtilAoss_WaitButtonsOpen(void);
void DWCUtilAoss_Main(void);
void DWCUtilAoss_HandleInput(void);
void DWCUtilAoss_unk_02081a4c(void);
void DWCUtilAoss_CheckResult(void);
void DWCUtilAoss_BeginClose(void);
void DWCUtilAoss_StartFadeOut(void);
void DWCUtilAoss_WaitFadeOut(void);
void DWCUtilAoss_VBlankTask(void);
void DWCUtilAoss_WaitMessageResult(void);
void DWCUtilAoss_WaitMessageClosed(void);
void DWCUtilAoss_WaitAfterSuccess(void);
void DWCUtilAoss_Cancel(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_AOSS_H */
