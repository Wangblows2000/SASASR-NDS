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

extern void *(*data_02121dec)(u32 size);
u8 *func_020bb670(u32 *out, UnkStruct_020be970 *c);
void func_020bb70c(u32 n, UnkStruct_020be970 *c);
void func_020d5208(const void *src, void *dst, u32 size);
void func_020bdf28(UnkStruct_020be970_Ssl *ssl, u8 *buf);

void func_020be970(UnkStruct_020be970 *c) {
    UnkStruct_020be970_Ssl *ssl = c->ssl;
    u32 n;
    u8 *p;
    u32 rem;
    BOOL done;
    if (ssl->rbuf == 0) {
        if (c->got < 5) return;
        p = func_020bb670(&n, c);
        n = (p[3] << 8) + p[4] + 5;
        if (n > 0x4805) {
            ssl->state = 9;
            return;
        }
        ssl->rbuf = data_02121dec(n);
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
    p = func_020bb670(&n, c);
    rem = ssl->rlen - ssl->rgot;
    if (n >= rem) {
        n = rem;
        done = TRUE;
    } else {
        done = FALSE;
    }
    func_020d5208(p, ssl->rbuf + ssl->rgot, n);
    func_020bb70c(n, c);
    if (done) {
        func_020bdf28(ssl, ssl->rbuf);
        if (ssl->f456 == 0) ssl->rbuf = 0;
    } else {
        ssl->rgot += n;
    }
}

#pragma thumb reset
