#ifndef LIBS_DWC_UTIL_UTIL_MOVE_SEND_H
#define LIBS_DWC_UTIL_UTIL_MOVE_SEND_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210dd24[];
extern u8 sResult_util_move_send[];

void DWCUtilMoveSend_Init(void);
void DWCUtilMoveSend_LoadGraphics(void);
void DWCUtilMoveSend_StartFadeIn(void);
void DWCUtilMoveSend_WaitFadeIn(void);
void DWCUtilMoveSend_Main(void);
void DWCUtilMoveSend_unk_02080944(void);
void DWCUtilMoveSend_unk_02080948(void);
void DWCUtilMoveSend_StartFadeOut(void);
void DWCUtilMoveSend_WaitFadeOut(void);
void DWCUtilMoveSend_OnMultibootEvent(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_MOVE_SEND_H */
