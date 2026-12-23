#ifndef LIBS_DWC_UTIL_UTIL_USB_DONE_H
#define LIBS_DWC_UTIL_UTIL_USB_DONE_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210e1e4[];
extern u8 sTimer_util_usb_done[];

void DWCUtilUsbDone_Init(void);
void DWCUtilUsbDone_LoadGraphics(void);
void DWCUtilUsbDone_StartFadeIn(void);
void DWCUtilUsbDone_WaitFadeIn(void);
void DWCUtilUsbDone_Main(void);
void DWCUtilUsbDone_unk_02087950(void);
void DWCUtilUsbDone_StartFadeOut(void);
void DWCUtilUsbDone_WaitFadeOut(void);
void DWCUtilUsbDone_CheckTimer(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_USB_DONE_H */
