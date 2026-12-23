#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x30];
    u8 has_sess;     /* 0x030 */
    u8 pad31[3];
    u8 crand[0x20];  /* 0x034 */
    u8 pad54[0x20];
    u8 sessid[0x20]; /* 0x074 */
    u8 pad94[0x455 - 0x94];
    u8 state;        /* 0x455 */
} UnkStruct_020be4ac_Ssl;

typedef struct {
    u8 pad0[0xc];
    UnkStruct_020be4ac_Ssl *ssl; /* 0x0c */
    u8 pad10[8];
    u16 port;                    /* 0x18 */
    u16 pad1a;
    u32 ip;                      /* 0x1c */
} UnkStruct_020be4ac;

extern void *(*CPSiAlloc)(u32 size);
extern void (*CPSiFree)(void *p);
extern u16 pairlist[];
u32 date2sec(void);
void set_random(u8 *out, s32 len);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
void find_session_from_IP(UnkStruct_020be4ac_Ssl *ssl, u32 ip, u16 port);
void update_digest(UnkStruct_020be4ac_Ssl *ssl, u8 *buf, u32 len);
u32 CPSi_TcpWrite2Raw(u8 *d1, u32 l1, u8 *d2, u32 l2, UnkStruct_020be4ac *c);

void send_client_hello(UnkStruct_020be4ac *c) {
    UnkStruct_020be4ac_Ssl *ssl = c->ssl;
    u8 *buf = CPSiAlloc(0x98);
    u8 *p;
    u32 t;
    u32 i;
    s32 len;
    if (buf == 0) {
        ssl->state = 9;
        return;
    }
    p = buf + 9;
    p[0] = 3;
    p[1] = 0;
    t = date2sec();
    ssl->crand[0] = t >> 24;
    ssl->crand[1] = t >> 16;
    ssl->crand[2] = t >> 8;
    ssl->crand[3] = t;
    set_random(ssl->crand + 4, 0x1c);
    MI_CpuCopy8(ssl->crand, p + 2, 0x20);
    find_session_from_IP(ssl, c->ip, c->port);
    if (ssl->has_sess) {
        p[0x22] = 0x20;
        MI_CpuCopy8(ssl->sessid, p + 0x23, 0x20);
        p += 0x43;
    } else {
        p += 0x22;
        *p++ = 0;
    }
    *p++ = 0;
    *p++ = 4;
    for (i = 0; i < 2; i++) {
        *p++ = pairlist[i] >> 8;
        *p++ = *(volatile u16 *)&pairlist[i];
    }
    *p++ = 1;
    *p++ = 0;
    len = (p - buf) - 5;
    buf[0] = 0x16;
    buf[1] = 3;
    buf[2] = 0;
    buf[3] = len >> 8;
    buf[4] = len;
    buf[5] = 1;
    buf[6] = (len - 4) >> 16;
    buf[7] = (len - 4) >> 8;
    buf[8] = len - 4;
    CPSi_TcpWrite2Raw(buf, len + 5, 0, 0, c);
    update_digest(ssl, buf + 5, len);
    CPSiFree(buf);
}

#pragma thumb reset
