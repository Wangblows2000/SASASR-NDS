#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char data[0x578];
    s32 len;
} UnkBuf_020b1c98;

typedef struct {
    s32 sock;
    char f4[0x80];
    u8 f84[0x24];
    s32 fa8;
    u32 fac;
    u32 fb0;
    u32 fb4;
    u8 padb8[8];
    s32 fc0;
    u8 padc4[4];
    s32 fc8;
    u8 fcc[0x104 - 0xcc];
    s32 f104;
    u16 f108;
} UnkStruct_020b1c98;

extern s32 num_local_ips;
extern void *local_ip_list[];
extern char data_02112f68[];
extern char data_02112f74[];
extern char data_02112f80[];
extern char data_02112f88[];
extern char data_02112f8c[];
extern char data_02112f90[];
extern char data_02112fa0[];
extern char data_02112fac[];
extern char data_02112fb8[];
extern char data_02112fc4[];

void qr2_write_packet_header(UnkBuf_020b1c98 *b, s32 type, void *p);
void qr2_buffer_addA(UnkBuf_020b1c98 *b, const char *s);
void qr2_buffer_add_int(UnkBuf_020b1c98 *b, s32 v);
const char *SOC_InetNtoA(void *p);
s32 OS_SPrintf(char *dst, const char *fmt, ...);
void memcpy(void *dst, const void *src, u32 n);
void qr_build_query_reply(void *a, void *b, s32 c0, s32 d0, s32 c1, s32 d1, s32 c2, s32 d2);
s32 sendto(s32 sock, const void *buf, s32 len, s32 flags, void *to, s32 tolen);
u32 current_time(void);
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
void gsDebugBinary(s32 type, s32 cat, s32 level, const void *buf, s32 len);

void send_heartbeat(UnkStruct_020b1c98 *c, s32 arg) {
    UnkBuf_020b1c98 buf;
    UnkBuf_020b1c98 tmpbuf;
    char num[0x14];
    s32 i;
    u32 t;

    buf.len = 0;
    qr2_write_packet_header(&buf, 3, c->f84);
    for (i = 0; i < num_local_ips; i++) {
        OS_SPrintf(num, data_02112f68, i);
        qr2_buffer_addA(&buf, num);
        qr2_buffer_addA(&buf, SOC_InetNtoA(local_ip_list[i]));
    }
    qr2_buffer_addA(&buf, data_02112f74);
    qr2_buffer_add_int(&buf, c->fc0);
    qr2_buffer_addA(&buf, data_02112f80);
    qr2_buffer_addA(&buf, c->fc8 ? data_02112f88 : data_02112f8c);
    if (arg) {
        qr2_buffer_addA(&buf, data_02112f90);
        qr2_buffer_add_int(&buf, arg);
    }
    qr2_buffer_addA(&buf, data_02112fa0);
    qr2_buffer_addA(&buf, c->f4);
    if (c->fa8) {
        qr2_buffer_addA(&buf, data_02112fac);
        qr2_buffer_add_int(&buf, c->f104);
        qr2_buffer_addA(&buf, data_02112fb8);
        qr2_buffer_add_int(&buf, c->f108);
    }
    if (arg != 2) {
        memcpy(tmpbuf.data, buf.data, buf.len);
        tmpbuf.len = buf.len;
        qr_build_query_reply(c, tmpbuf.data, 0xff, 0, 0xff, 0, 0xff, 0);
        if (0x578 - tmpbuf.len < 1) {
            tmpbuf.len = buf.len;
            qr_build_query_reply(c, tmpbuf.data, 0xff, 0, 0, 0, 0, 0);
        }
        memcpy(buf.data, tmpbuf.data, tmpbuf.len);
        buf.len = tmpbuf.len;
    } else if (0x578 - buf.len >= 1) {
        buf.data[buf.len++] = 0;
    }
    sendto(c->sock, buf.data, buf.len, 0, c->fcc, 8);
    t = current_time();
    c->fac = t;
    c->fb0 = t;
    if (arg) {
        c->fb4 = 0;
    }
    gsDebugFormat(3, 0, 0x10, data_02112fc4, buf.len);
    gsDebugBinary(3, 0, 0x20, buf.data, buf.len);
}

#pragma thumb reset
