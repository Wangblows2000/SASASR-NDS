#ifndef LIBS_DWC_UTIL_UTIL_MOVE_CANCELLED_H
#define LIBS_DWC_UTIL_UTIL_MOVE_CANCELLED_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210dd4c[];
extern u8 sTimer_util_move_cancelled[];

void DWCUtilMoveCancelled_Init(void);
void DWCUtilMoveCancelled_LoadGraphics(void);
void DWCUtilMoveCancelled_StartFadeIn(void);
void DWCUtilMoveCancelled_WaitFadeIn(void);
void DWCUtilMoveCancelled_Main(void);
void DWCUtilMoveCancelled_unk_02081008(void);
void DWCUtilMoveCancelled_StartFadeOut(void);
void DWCUtilMoveCancelled_WaitFadeOut(void);
void DWCUtilMoveCancelled_UpdateTimer(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_MOVE_CANCELLED_H */
