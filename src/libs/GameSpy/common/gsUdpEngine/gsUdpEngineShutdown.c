/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gsUdpEngineGetEngine();
extern u8 data_0210f4fc[];
s32 gsDebugFormat();
s32 gt2CloseSocket();
s32 ArrayFree();

s32 gsUdpEngineShutdown(void) {
    s32 t0 = gsUdpEngineGetEngine();
    if (*(u32 *)((u8 *)t0 + 0xc) == 0) {
        gsDebugFormat(0xa, 0, 0xf, data_0210f4fc);
        return 3;
    }
    gt2CloseSocket(*(u32 *)t0);
    ArrayFree(*(u32 *)((u8 *)t0 + 0x8));
    ArrayFree(*(u32 *)((u8 *)t0 + 0x4));
    *(u32 *)((u8 *)t0 + 0xc) = 0;
    return 0;
}

#pragma thumb reset
