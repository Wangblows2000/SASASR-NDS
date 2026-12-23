/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CPS_TcpShutdown();

s32 SOCLi_ShutdownCallBack(u8 *p0) {
    s32 t0 = *(s8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x4) + 0xaf);
    s32 t1 = *(u32 *)((u8 *)p0 + 0x4);
    s32 v2 = 1;
    if (t0 != 0) {
        s32 v3 = v2;
        if (t0 != 4) {
            v3 = 0;
        }
        v2 = v3;
    }
    if (v2 != 0) {
        CPS_TcpShutdown(t0, t1, v2);
    }
    return 0;
}

#pragma thumb reset
