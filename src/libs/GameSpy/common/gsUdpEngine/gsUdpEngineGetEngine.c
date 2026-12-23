/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sUdpEngine_gsUdpEngine[];

s32 gsUdpEngineGetEngine(void) {
    return (s32)sUdpEngine_gsUdpEngine;
}

#pragma thumb reset
