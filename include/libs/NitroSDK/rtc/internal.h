#ifndef LIBS_NITROSDK_RTC_INTERNAL_H
#define LIBS_NITROSDK_RTC_INTERNAL_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void RTCi_ReadRawDateTimeAsync(void);
void RTCi_ReadRawDateAsync(void);
void RTCi_ReadRawTimeAsync(void);
void RTCi_WriteRawStatus2Async(void);
s32 RtcSendPxiCommand(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_RTC_INTERNAL_H */
