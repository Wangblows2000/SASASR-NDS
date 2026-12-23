#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pre[0x30];     /* 0x000 */
    u8 pad30[0x455 - 0x30];
    u8 state;         /* 0x455 */
    u8 pad456[0x494 - 0x456];
    u8 mod[0x100];    /* 0x494 */
    s32 modlen;       /* 0x594 */
    u8 exp[8];        /* 0x598 */
    s32 explen;       /* 0x5a0 */
    u8 pad5a4[8];
    u8 flag5ac;       /* 0x5ac */
} UnkStruct_020be5c4_Ssl;

typedef struct {
    u8 pad0[0xc];
    UnkStruct_020be5c4_Ssl *ssl; /* 0x0c */
} UnkStruct_020be5c4;

extern void *(*CPSiAlloc)(u32 size);
extern void (*CPSiFree)(void *p);
extern u8 sNoCertificateAlert_ssl[];
void CPSi_big_from_char(u16 *r, const u8 *in, s32 len, s32 n);
void CPSi_big_power(u16 *r, u16 *a, u16 *e, s32 n, u16 *m);
s32 enter_computebound(void);
void exit_computebound(s32 p0);
void set_random(u8 *out, s32 len);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
void update_digest(UnkStruct_020be5c4_Ssl *ssl, u8 *buf, u32 len);
u32 CPSi_TcpWrite2Raw(u8 *d1, u32 l1, u8 *d2, u32 l2, UnkStruct_020be5c4 *c);

void send_client_key_exchange(UnkStruct_020be5c4 *c) {
    UnkStruct_020be5c4_Ssl *ssl = c->ssl;
    s32 t;
    u16 *a;
    u16 *b;
    u16 *m;
    u8 *pm;
    u16 *buf;
    u8 *out;
    s32 i;
    u8 *p;
    s32 n;
    s32 h;
    if (ssl->flag5ac) {
        CPSi_TcpWrite2Raw(sNoCertificateAlert_ssl, 7, 0, 0, c);
    }
    ssl->pre[0] = 3;
    ssl->pre[1] = 0;
    set_random(ssl->pre + 2, 0x2e);
    n = ssl->modlen;
    h = n * 2 / 2;
    pm = CPSiAlloc(n);
    if (pm == 0) {
        ssl->state = 9;
        return;
    }
    pm[0] = 0;
    pm[1] = 2;
    set_random(pm + 2, n - 0x33);
    pm[(u32)(n - 0x31)] = 0;
    MI_CpuCopy8(ssl, pm + n - 0x30, 0x30);
    buf = CPSiAlloc(h * 8);
    if (buf == 0) {
        CPSiFree(pm);
        ssl->state = 9;
        return;
    }
    a = buf + h;
    b = a + h;
    m = b + h;
    CPSi_big_from_char(a, pm, n, h);
    CPSi_big_from_char(b, ssl->exp, ssl->explen, h);
    CPSi_big_from_char(m, ssl->mod, n, h);
    t = enter_computebound();
    CPSi_big_power(buf, a, b, h, m);
    exit_computebound(t);
    out = CPSiAlloc(n + 0x49);
    if (out == 0) {
        CPSiFree(pm);
        CPSiFree(buf);
        ssl->state = 9;
        return;
    }
    out[0] = 0x16;
    out[1] = 3;
    out[2] = 0;
    out[3] = (n + 4) >> 8;
    out[4] = n + 4;
    out[5] = 0x10;
    out[6] = n >> 16;
    out[7] = n >> 8;
    out[8] = n;
    p = out + 9;
    if (n & 1) {
        *p++ = buf[n / 2];
    }
    for (i = n / 2 - 1; i >= 0; i--) {
        *p++ = buf[i] >> 8;
        *p++ = buf[i];
    }
    CPSi_TcpWrite2Raw(out, n + 9, 0, 0, c);
    update_digest(ssl, out + 5, n + 4);
    CPSiFree(out);
    CPSiFree(buf);
    CPSiFree(pm);
}

#pragma thumb reset
