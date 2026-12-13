#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkAddr_020b21c4;

typedef struct {
    u32 addr;
    u16 port;
    u16 pad6;
    u32 addr2;
    u16 port2;
    u16 pade;
    u8 pad10[4];
    u8 flags;
    u8 flags2;
    u8 pad16[6];
    u32 time;
    u32 id;
} UnkPkt_020b21c4;

typedef struct {
    s32 state;
    u8 pad4[4];
    u8 list[0x18];
    s32 sock;
    u8 pad24[4];
    u32 addr;
    u8 name[0x14];
    s32 namelen;
} UnkCtx_020b21c4;

typedef struct { u8 b[13]; } UnkMsg13_020b21c4;
typedef struct { u8 b[8]; } UnkMsg8_020b21c4;
typedef struct { u8 b[4]; } UnkB4_020b21c4;
static inline void CP4(void *d, const void *s) {
    u8 *dd = (u8 *)d;
    const u8 *ss = (const u8 *)s;
    dd[0] = ss[0];
    dd[1] = ss[1];
    dd[2] = ss[2];
    dd[3] = ss[3];
}

extern UnkMsg13_020b21c4 data_02113598;
extern UnkMsg8_020b21c4 data_021135a8;

u32 func_0209c198(void);
s32 func_0209bdd8(s32 sock, const void *buf, s32 len, s32 flags, void *to, s32 tolen);
void func_020b2128(void *list, UnkPkt_020b21c4 *p);

#define HTONL(x) ((u8)((x) >> 24) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))

void func_020b21c4(UnkCtx_020b21c4 *c, UnkPkt_020b21c4 *p) {
    u8 buf[0x100];
    UnkAddr_020b21c4 sa;
    u32 id;
    BOOL sent;
    s32 len;
    s32 n;
    s32 i;

    sa.family = 2;
    sent = FALSE;
    n = 0;
    p->time = func_0209c198();
    if (!(p->flags & 0x20)) {
        if (c->state == 1) {
            if (p->flags & 0x80) {
                buf[0] = 0xfe;
                buf[1] = 0xfd;
                buf[2] = 9;
                CP4(buf + 3, &p->time);
                len = 7;
            } else {
                id = HTONL(p->id);
                buf[0] = 0xfe;
                buf[1] = 0xfd;
                buf[2] = 0;
                CP4(buf + 3, &p->time);
                n += 7;
                if (id != 0) {
                    CP4(buf + n, &id);
                    n += 4;
                }
                if (p->flags & 4) {
                    buf[n++] = c->namelen;
                    for (i = 0; i < c->namelen; i++) {
                        buf[n++] = c->name[i];
                    }
                    buf[n] = 0;
                    buf[(u32)(n + 1)] = 0;
                    len = n + 2;
                } else {
                    buf[n] = 0xff;
                    buf[(u32)(n + 1)] = 0xff;
                    buf[(u32)(n + 2)] = 0xff;
                    buf[(u32)(n + 3)] = 1;
                    len = n + 4;
                }
            }
        } else if (p->flags & 4) {
            __memcpy(buf, &data_02113598, 13);
            len = 13;
        } else {
            __memcpy(buf, &data_021135a8, 8);
            len = 8;
        }
        if (p->addr == c->addr && (p->flags2 & 2)) {
            sa.addr = p->addr2;
            sa.port = p->port2;
        } else {
            sa.addr = p->addr;
            sa.port = p->port;
        }
        func_0209bdd8(c->sock, buf, len, 0, &sa, 8);
        sent = TRUE;
    }
    if (sent) {
        func_020b2128(c->list, p);
        return;
    }
    p->time = 0;
}

#pragma thumb reset
