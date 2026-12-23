/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gsUdpEngineGetEngine();

s32 gsUdpEngineIsInitialized(void) {
    s32 t0 = gsUdpEngineGetEngine();
    return *(u32 *)((u8 *)t0 + 0xc);
}

#pragma thumb reset
