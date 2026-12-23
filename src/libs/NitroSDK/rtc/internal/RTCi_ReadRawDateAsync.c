/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 RtcSendPxiCommand();

void RTCi_ReadRawDateAsync(void) {
    RtcSendPxiCommand(0x11);
}

#pragma thumb reset
