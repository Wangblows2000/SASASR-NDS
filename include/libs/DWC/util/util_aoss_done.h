#ifndef LIBS_DWC_UTIL_UTIL_AOSS_DONE_H
#define LIBS_DWC_UTIL_UTIL_AOSS_DONE_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210dde0[];
extern u8 sTimer_util_aoss_done[];

void DWCUtilAossDone_Init(void);
void DWCUtilAossDone_LoadGraphics(void);
void DWCUtilAossDone_StartFadeIn(void);
void DWCUtilAossDone_WaitFadeIn(void);
void DWCUtilAossDone_Main(void);
void DWCUtilAossDone_unk_02081cec(void);
void DWCUtilAossDone_StartFadeOut(void);
void DWCUtilAossDone_WaitFadeOut(void);
void DWCUtilAossDone_UpdateTimer(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_AOSS_DONE_H */
