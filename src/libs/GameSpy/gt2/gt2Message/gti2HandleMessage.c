#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x20];
    s32 accepting;      /* 0x20 */
    u8 pad24[0x2c - 0x24];
    void *dumpCb;       /* 0x2c */
    u8 pad30[0x44 - 0x30];
    s32 hdrLen;         /* 0x44 */
} Sock_020ae138;

typedef struct {
    u8 pad0[0xc];
    s32 state;          /* 0x0c */
} Conn_020ae138;

extern u8 data_02111720[];

Conn_020ae138 *gti2SocketFindConnection(Sock_020ae138 *s, u32 ip, u16 port);
BOOL gti2DumpCallback(Sock_020ae138 *s, Conn_020ae138 *c, u32 ip, u16 port, s32 a, u8 *msg, s32 len, s32 b);
s32 memcmp(const void *a, const void *b, u32 n);
BOOL gti2UnrecognizedMessageCallback(Sock_020ae138 *s, u32 ip, u16 port, u8 *msg, s32 len, BOOL *handled);
BOOL gti2SendClosedOnSocket(Sock_020ae138 *s, u32 ip, u16 port);
s32 gti2NewIncomingConnection(Sock_020ae138 *s, Conn_020ae138 **c, u32 ip, u16 port);
BOOL gti2SendClosed(Conn_020ae138 *c);
BOOL gti2HandleAppUnreliable(Conn_020ae138 *c, u8 *msg, s32 len);
BOOL gti2HandleReliableMessage(Conn_020ae138 *c, u8 type, u8 *msg, s32 len);
BOOL gti2HandleUnreliableMessage(Conn_020ae138 *c, u8 type, u8 *msg, s32 len);

BOOL gti2HandleMessage(Sock_020ae138 *s, u8 *msg, s32 len, u32 ip, u16 port) {
    Conn_020ae138 *conn;
    BOOL handled;
    s32 hlen;
    u8 *hdr;
    BOOL magic;
    s32 r;

    hlen = len - s->hdrLen;
    hdr = msg + s->hdrLen;
    conn = gti2SocketFindConnection(s, ip, port);
    if (s->dumpCb != NULL) {
        if (!gti2DumpCallback(s, conn, ip, port, 0, msg, len, 0))
            return FALSE;
    }
    if (hlen > 2 && memcmp(hdr, data_02111720, 2) == 0)
        magic = TRUE;
    else
        magic = FALSE;
    if (conn == NULL) {
        if (!gti2UnrecognizedMessageCallback(s, ip, port, msg, len, &handled))
            return FALSE;
        if (handled)
            return TRUE;
        if (!(magic && hdr[2] == 1)) {
            if (!(magic && hdr[2] == 0x68)) {
                if (!gti2SendClosedOnSocket(s, ip, port))
                    return FALSE;
            }
            return TRUE;
        }
        if (!s->accepting)
            return TRUE;
        r = gti2NewIncomingConnection(s, &conn, ip, port);
        if (r != 0) {
            if (r != 5) {
                if (!gti2SendClosedOnSocket(s, ip, port))
                    return FALSE;
            }
            return TRUE;
        }
    }
    if (conn->state == 7) {
        if (!(magic && hdr[2] == 0x68)) {
            if (!gti2SendClosed(conn))
                return FALSE;
        }
        return TRUE;
    }
    if (magic && hlen >= 4 && memcmp(hdr + 2, data_02111720, 2) == 0) {
        hdr += 2;
        len -= 2;
        msg[3] = msg[1];
        msg[2] = msg[0];
        msg += 2;
        magic = FALSE;
    }
    if (!magic) {
        if (conn->state < 5) {
            if (!gti2UnrecognizedMessageCallback(s, ip, port, msg, len, &handled))
                return FALSE;
        } else {
            if (!gti2HandleAppUnreliable(conn, msg, len))
                return FALSE;
        }
        return TRUE;
    }
    if ((s32)hdr[2] < 8) {
        if (gti2HandleReliableMessage(conn, hdr[2], msg, len))
            return TRUE;
        return FALSE;
    }
    if (gti2HandleUnreliableMessage(conn, hdr[2], msg, len))
        return TRUE;
    return FALSE;
}

#pragma thumb reset
