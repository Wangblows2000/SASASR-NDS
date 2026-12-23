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

extern UnkStruct_02129b20 sInitialized_rtc_external;
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 e);
BOOL RTCi_ReadRawTimeAsync(void);

#pragma thumb on
s32 RTC_GetTimeAsync(u32 a, u32 b, u32 c) {
    u32 e = OS_DisableInterrupts();
    if (sInitialized_rtc_external.busy) {
        OS_RestoreInterrupts(e);
        return 1;
    }
    sInitialized_rtc_external.busy = 1;
    OS_RestoreInterrupts(e);
    sInitialized_rtc_external.x18 = 1;
    sInitialized_rtc_external.x1c = 0;
    sInitialized_rtc_external.xc = a;
    sInitialized_rtc_external.x8 = b;
    sInitialized_rtc_external.x14 = c;
    if (RTCi_ReadRawTimeAsync()) {
        return 0;
    }
    sInitialized_rtc_external.busy = 0;
    return 3;
}
#pragma thumb reset
