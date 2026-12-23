/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CPSi_TcpConnectRaw();
s32 CPSi_sha1_init();
s32 CPSi_md5_init();
s32 ssl_connect_try();

s32 CPSi_SslConnect(u8 *p0) {
    s32 t0 = *(u8 *)((u8 *)p0 + 0x8);
    s32 t1 = *(u32 *)((u8 *)p0 + 0xc);
    if (t0 != 4) {
        s32 t2 = CPSi_TcpConnectRaw(p0, t0);
        if (t2 != 0) {
            return 1;
        }
    }
    *(u8 *)((u8 *)t1 + 0x455) = 0;
    *(u32 *)((u8 *)t1 + 0x1d4) = 0;
    *(u8 *)((u8 *)t1 + 0x454) = 0;
    CPSi_sha1_init((t1 + 0x2ec), 0x1d4, 0);
    CPSi_md5_init((t1 + 0x3a4));
    s32 t3 = ssl_connect_try(p0);
    return t3;
}

#pragma thumb reset
