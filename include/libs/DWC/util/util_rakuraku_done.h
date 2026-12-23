#ifndef LIBS_DWC_UTIL_UTIL_RAKURAKU_DONE_H
#define LIBS_DWC_UTIL_UTIL_RAKURAKU_DONE_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210e028[];
extern u8 sTimer_util_rakuraku_done[];

void DWCUtilRakuRakuDone_Init(void);
void DWCUtilRakuRakuDone_LoadGraphics(void);
void DWCUtilRakuRakuDone_StartFadeIn(void);
void DWCUtilRakuRakuDone_WaitFadeIn(void);
void DWCUtilRakuRakuDone_Main(void);
void DWCUtilRakuRakuDone_unk_02085d8c(void);
void DWCUtilRakuRakuDone_StartFadeOut(void);
void DWCUtilRakuRakuDone_WaitFadeOut(void);
void DWCUtilRakuRakuDone_CheckTimer(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_RAKURAKU_DONE_H */
