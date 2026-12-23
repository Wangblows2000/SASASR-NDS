#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[4];
    s32 sock;
    s32 cap;
} Conn_020ac2bc;

typedef struct {
    u8 pad0[8];
    s32 len;
    u8 padC[0x18 - 0xc];
    s32 cap;
    u8 pad1c[0x28 - 0x1c];
    char *buf;
    s32 state;
} State_020ac2bc;

extern Conn_020ac2bc sXcodeKey_gstats;
extern State_020ac2bc sState_gstats;

BOOL SocketReadable(s32 sock);
void *gsirealloc(void *p, u32 size);
s32 recv(s32 sock, void *buf, s32 len, s32 flags);
void CloseStatsConnection(void);
s32 ProcessInBuffer(char *p, s32 len);
void memmove(void *dst, const void *src, u32 n);

BOOL PersistThink(void) {
    s32 n;
    s32 k;
    s32 sock;
    s32 cap;
    Conn_020ac2bc *c = &sXcodeKey_gstats;
    sock = c->sock;
    if (sock == -1)
        return FALSE;
    if (sState_gstats.state != 5)
        return FALSE;
    if (SocketReadable(sock)) {
        do {
            if (sState_gstats.cap - sState_gstats.len < 0x80) {
                if (sState_gstats.cap < 0x100)
                    sState_gstats.cap = cap = 0x100;
                else
                    cap = sState_gstats.cap = sState_gstats.cap * 2;
                sState_gstats.buf = gsirealloc(sState_gstats.buf, cap + 1);
                if (sState_gstats.buf == 0)
                    return FALSE;
            }
            n = recv(c->sock, sState_gstats.buf + sState_gstats.len,
                              sState_gstats.cap - sState_gstats.len, 0);
            if (n <= 0) {
                CloseStatsConnection();
                return FALSE;
            }
            sState_gstats.len += n;
            sState_gstats.buf[sState_gstats.len] = 0;
            k = ProcessInBuffer(sState_gstats.buf, sState_gstats.len);
            if (k == sState_gstats.len) {
                sState_gstats.len = 0;
            } else {
                memmove(sState_gstats.buf, sState_gstats.buf + k, sState_gstats.len - k);
                sState_gstats.len -= k;
            }
        } while (SocketReadable(c->sock));
    }
    if (sXcodeKey_gstats.sock == -1)
        return FALSE;
    return TRUE;
}

#pragma thumb reset
