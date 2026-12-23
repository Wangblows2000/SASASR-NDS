/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gsUdpEngineGetEngine();
extern u8 data_0210f4fc[];
s32 gsDebugFormat();

s32 gsUdpEngineGetLocalPort(void) {
    s32 t0 = gsUdpEngineGetEngine();
    if (*(u32 *)((u8 *)t0 + 0xc) == 0) {
        gsDebugFormat(0xa, 0, 1, data_0210f4fc);
        return 0;
    }
    return *(u16 *)((u8 *)t0 + 0x38);
}

#pragma thumb reset
