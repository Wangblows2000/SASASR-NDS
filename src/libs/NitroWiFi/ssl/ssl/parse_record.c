#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x454];
    u8 server;  /* 0x454 */
    u8 state;   /* 0x455 */
} UnkStruct_020be1c4_Ssl;

typedef struct {
    u8 pad0[8];
    u8 type;                     /* 0x08 */
    u8 pad9[3];
    UnkStruct_020be1c4_Ssl *ssl; /* 0x0c */
} UnkStruct_020be1c4;

extern void *(*CPSiAlloc)(u32 size);
extern void (*CPSiFree)(void *p);
u8 *CPSi_TcpReadRaw(u32 *out, UnkStruct_020be1c4 *c);
void CPSi_SocConsumeRaw(u32 n, UnkStruct_020be1c4 *c);
s32 tcp_read_raw_nbytes(u8 *dst, u32 len, UnkStruct_020be1c4 *c);
void client_hello_v2(UnkStruct_020be1c4_Ssl *ssl, u8 *p);
void update_digest(UnkStruct_020be1c4_Ssl *ssl, u8 *buf, u32 len);
void parse_record_in_buf(UnkStruct_020be1c4_Ssl *ssl, u8 *buf);

u8 parse_record(UnkStruct_020be1c4 *c) {
    UnkStruct_020be1c4_Ssl *ssl = c->ssl;
    u32 n;
    u8 *p;
    u8 *buf;
    do {
        p = CPSi_TcpReadRaw(&n, c);
        if (n >= 5) goto have;
    } while (n != 0 && c->type != 0);
    { ssl->state = 9; return 9; }
have:
    if (p[0] == 0x80) {
        if (ssl->server != 0 && ssl->state == 0) {
            n = p[1];
            CPSi_SocConsumeRaw(2, c);
            buf = CPSiAlloc(n);
            if (buf == 0) { ssl->state = 9; return 9; }
            if (tcp_read_raw_nbytes(buf, n, c) == 0 && buf[0] == 1) {
                client_hello_v2(ssl, buf + 1);
            } else {
                ssl->state = 9;
            }
            update_digest(ssl, buf, n);
            CPSiFree(buf);
        } else {
            ssl->state = 9;
        }
    } else {
        n = (p[3] << 8) + p[4] + 5;
        if (n > 0x4805) { ssl->state = 9; return 9; }
        buf = CPSiAlloc(n);
        if (buf == 0) { ssl->state = 9; return 9; }
        if (tcp_read_raw_nbytes(buf, n, c) != 0) {
            CPSiFree(buf);
            ssl->state = 9;
            return 9;
        }
        parse_record_in_buf(ssl, buf);
    }
    return ssl->state;
}

#pragma thumb reset
