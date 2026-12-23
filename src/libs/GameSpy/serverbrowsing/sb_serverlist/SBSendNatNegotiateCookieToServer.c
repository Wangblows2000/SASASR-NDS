#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 b[4]; } Addr_020b4cdc;
typedef struct { u8 b[2]; } Port_020b4cdc;
typedef struct {
    u8 magic[6];
    u8 val[4];
} Buf_020b4cdc;

int SBSendMessageToServer(void *o, u32 ip, u32 port, void *data, int n);

int SBSendNatNegotiateCookieToServer(void *o, u32 ip, u32 port, u32 val) {
    Buf_020b4cdc buf;
    u8 *d;
    u8 *s;
    buf.magic[0] = 0xfd;
    buf.magic[1] = 0xfc;
    buf.magic[2] = 0x1e;
    buf.magic[3] = 0x66;
    buf.magic[4] = 0x6a;
    buf.magic[5] = 0xb2;
    val = (u8)(val >> 24) | ((val >> 8) & 0x0000ff00) | ((val << 8) & 0x00ff0000) | ((val << 24) & 0xff000000);
    d = buf.val;
    s = (u8 *)&val;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    return SBSendMessageToServer(o, ip, port, &buf, 10);
}

#pragma thumb reset
