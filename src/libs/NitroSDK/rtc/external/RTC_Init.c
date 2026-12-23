#include <nitro/types.h>

typedef struct {
    u16 init;
    u16 pad2;
    u32 busy;
    u32 x8;
    u32 xc;
    u32 x10;
    u32 x14;
    u32 x18;
    u32 x1c;
    u32 x20;
} UnkStruct_02129b20;

typedef void (*PxiCb)(u32 tag, u32 data, BOOL err);
extern UnkStruct_02129b20 sInitialized_rtc_external;
void PXI_Init(void);
BOOL PXI_IsCallbackReady(u32 tag, u32 proc);
void PXI_SetFifoRecvCallback(u32 tag, PxiCb cb);
void RtcCommonCallback(u32 tag, u32 data, BOOL err);

#pragma thumb on
void RTC_Init(void) {
    if (sInitialized_rtc_external.init == 0) {
        sInitialized_rtc_external.init = 1;
        sInitialized_rtc_external.busy = 0;
        sInitialized_rtc_external.x8 = 0;
        sInitialized_rtc_external.x20 = 0;
        sInitialized_rtc_external.xc = 0;
        sInitialized_rtc_external.x10 = 0;
        PXI_Init();
        while (!PXI_IsCallbackReady(5, 1)) {
        }
        PXI_SetFifoRecvCallback(5, RtcCommonCallback);
    }
}
#pragma thumb reset
