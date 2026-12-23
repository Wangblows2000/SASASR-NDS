/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gsUdpEngineGetEngine();
extern u8 data_0210f4fc[];
s32 gsDebugFormat();
s32 ArrayLength();

s32 gsUdpEngineNoMoreMsgHandlers(void) {
    s32 t0 = gsUdpEngineGetEngine();
    if (*(u32 *)((u8 *)t0 + 0xc) == 0) {
        gsDebugFormat(0xa, 0, 0xf, data_0210f4fc);
        return 1;
    }
    s32 t1 = ArrayLength(*(u32 *)((u8 *)t0 + 0x8));
    if (t1 == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
