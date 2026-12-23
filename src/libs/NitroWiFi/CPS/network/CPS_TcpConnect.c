/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 OSi_ThreadInfo[];
s32 CPSi_SslConnect();
s32 CPSi_TcpConnectRaw();

s32 CPS_TcpConnect(void) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)OSi_ThreadInfo + 0x4) + 0xa4);
    if (t0 != 0) {
        s32 t1 = *(u8 *)((u8 *)t0 + 0x9);
        if (t1 != 0) {
            s32 t2 = CPSi_SslConnect(t0, t1);
            return t2;
        }
        s32 t3 = CPSi_TcpConnectRaw();
        return t3;
    }
    return 1;
}

#pragma thumb reset
