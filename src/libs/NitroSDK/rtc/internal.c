#include <nitro/types.h>
#include "libs/NitroSDK/rtc/internal.h"
#include "libs/NitroSDK/pxi/pxi_fifo.h"

#pragma thumb on

void RTCi_ReadRawDateTimeAsync(void) {
    RtcSendPxiCommand(0x10);
}

void RTCi_ReadRawDateAsync(void) {
    RtcSendPxiCommand(0x11);
}

void RTCi_ReadRawTimeAsync(void) {
    RtcSendPxiCommand(0x12);
}

void RTCi_WriteRawStatus2Async(void) {
    RtcSendPxiCommand(0x27);
}

s32 RtcSendPxiCommand(s32 p0) {
    s32 t0 = PXI_SendWordByFifo(5, (0x7f00 & ((s32)p0 << 8)), 0);
    s32 v1 = 0;
    if (t0 >= 0) {
        v1 = 1;
    }
    return v1;
}

#pragma thumb reset

