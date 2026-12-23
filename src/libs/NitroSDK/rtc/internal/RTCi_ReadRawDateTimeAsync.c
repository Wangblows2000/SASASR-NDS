/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 RtcSendPxiCommand();

void RTCi_ReadRawDateTimeAsync(void) {
    RtcSendPxiCommand(0x10);
}

#pragma thumb reset
