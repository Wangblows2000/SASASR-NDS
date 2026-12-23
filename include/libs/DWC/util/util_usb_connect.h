#ifndef LIBS_DWC_UTIL_UTIL_USB_CONNECT_H
#define LIBS_DWC_UTIL_UTIL_USB_CONNECT_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210e23c[];
extern u8 data_0210e254[];
extern u8 data_0210e26c[];
extern u8 sResult_util_usb_connect;

s32 PAD_DetectFold_util_usb_connect(void);
void DWCUtilUsbConnect_Init(void);
void DWCUtilUsbConnect_LoadGraphics(void);
void DWCUtilUsbConnect_StartFadeIn(void);
void DWCUtilUsbConnect_WaitFadeIn(void);
void DWCUtilUsbConnect_WaitButtonsOpen(void);
void DWCUtilUsbConnect_Main(void);
void DWCUtilUsbConnect_HandleInput(void);
void DWCUtilUsbConnect_unk_02087df4(void);
void DWCUtilUsbConnect_CheckResult(void);
void DWCUtilUsbConnect_BeginClose(void);
void DWCUtilUsbConnect_StartFadeOut(void);
void DWCUtilUsbConnect_WaitFadeOut(void);
void DWCUtilUsbConnect_OnUsbResult(s32 sel);
void DWCUtilUsbConnect_WaitMessageResult(void);
void DWCUtilUsbConnect_WaitMessageClosed(void);
void DWCUtilUsbConnect_WaitRetryResult(void);
void DWCUtilUsbConnect_WaitRetryClosed(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_USB_CONNECT_H */
