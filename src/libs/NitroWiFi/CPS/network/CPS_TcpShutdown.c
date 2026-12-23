/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 OSi_ThreadInfo[];
s32 CPSi_SslShutdown();
s32 CPSi_TcpShutdownRaw();

void CPS_TcpShutdown(void) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)OSi_ThreadInfo + 0x4) + 0xa4);
    if (t0 != 0) {
        if (*(u8 *)((u8 *)t0 + 0x9) != 0) {
            CPSi_SslShutdown(t0);
        }
        CPSi_TcpShutdownRaw(t0);
    }
}

#pragma thumb reset
