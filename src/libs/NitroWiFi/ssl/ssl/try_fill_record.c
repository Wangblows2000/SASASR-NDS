#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x455];
    u8 state;        /* 0x455 */
    u8 f456;         /* 0x456 */
    u8 pad457[0x824 - 0x457];
    u8 *rbuf;        /* 0x824 */
    u32 rlen;        /* 0x828 */
    u32 rgot;        /* 0x82c */
} UnkStruct_020be970_Ssl;

typedef struct {
    u8 pad0[0xc];
    UnkStruct_020be970_Ssl *ssl; /* 0x0c */
    u8 pad10[0x40];
    u32 got;                     /* 0x50 */
} UnkStruct_020be970;

extern void *(*CPSiAlloc)(u32 size);
u8 *CPSi_TcpReadRaw(u32 *out, UnkStruct_020be970 *c);
void CPSi_SocConsumeRaw(u32 n, UnkStruct_020be970 *c);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
void parse_record_in_buf(UnkStruct_020be970_Ssl *ssl, u8 *buf);

void try_fill_record(UnkStruct_020be970 *c) {
    UnkStruct_020be970_Ssl *ssl = c->ssl;
    u32 n;
    u8 *p;
    u32 rem;
    BOOL done;
    if (ssl->rbuf == 0) {
        if (c->got < 5) return;
        p = CPSi_TcpReadRaw(&n, c);
        n = (p[3] << 8) + p[4] + 5;
        if (n > 0x4805) {
            ssl->state = 9;
            return;
        }
        ssl->rbuf = CPSiAlloc(n);
        if (ssl->rbuf == 0) {
            ssl->state = 9;
            return;
        }
        ssl->rlen = n;
        ssl->rgot = 0;
        ssl->f456 = 0;
    } else if (c->got == 0) {
        return;
    }
    p = CPSi_TcpReadRaw(&n, c);
    rem = ssl->rlen - ssl->rgot;
    if (n >= rem) {
        n = rem;
        done = TRUE;
    } else {
        done = FALSE;
    }
    MI_CpuCopy8(p, ssl->rbuf + ssl->rgot, n);
    CPSi_SocConsumeRaw(n, c);
    if (done) {
        parse_record_in_buf(ssl, ssl->rbuf);
        if (ssl->f456 == 0) ssl->rbuf = 0;
    } else {
        ssl->rgot += n;
    }
}

#pragma thumb reset
