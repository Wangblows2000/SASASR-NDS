/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 OSi_ThreadInfo[];
s32 udp_read_raw();
s32 CPSi_SslRead();
s32 CPSi_TcpReadRaw();

s32 CPS_SocRead(u8 *p0) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)OSi_ThreadInfo + 0x4) + 0xa4);
    if (t0 != 0) {
        s32 t1 = ((u32)((*(u8 *)((u8 *)t0 + 0x8) + 0xf6) << 0x18) >> 0x18);
        if ((u32)t1 <= (u32)1) {
            s32 t2 = udp_read_raw(p0, t0, t1);
            return t2;
        }
        s32 t3 = *(u8 *)((u8 *)t0 + 0x9);
        if (t3 != 0) {
            s32 t4 = CPSi_SslRead(p0, t0, t3);
            return t4;
        }
        s32 t5 = CPSi_TcpReadRaw();
        return t5;
    }
    *(u32 *)p0 = 0;
    return 0;
}

#pragma thumb reset
