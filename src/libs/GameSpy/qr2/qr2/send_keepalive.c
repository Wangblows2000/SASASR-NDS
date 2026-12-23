#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char data[0x578];
    s32 len;
} UnkBuf_020b1c1c;

typedef struct {
    s32 sock;
    u8 pad4[0x80];
    u8 f84[0x2c];
    u32 fb0;
    u8 padb4[0x18];
    u8 fcc[8];
} UnkStruct_020b1c1c;

extern char data_02112f4c[];
void qr2_write_packet_header(UnkBuf_020b1c1c *b, s32 type, void *p);
s32 sendto(s32 sock, const void *buf, s32 len, s32 flags, void *to, s32 tolen);
u32 current_time(void);
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);

void send_keepalive(UnkStruct_020b1c1c *c) {
    UnkBuf_020b1c1c buf;
    buf.len = 0;
    qr2_write_packet_header(&buf, 8, c->f84);
    sendto(c->sock, buf.data, buf.len, 0, c->fcc, 8);
    c->fb0 = current_time();
    gsDebugFormat(3, 0, 0x10, data_02112f4c, buf);
}

#pragma thumb reset
