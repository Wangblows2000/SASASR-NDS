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

Conn_020ae138 *func_020aec04(Sock_020ae138 *s, u32 ip, u16 port);
BOOL func_020ad0c0(Sock_020ae138 *s, Conn_020ae138 *c, u32 ip, u16 port, s32 a, u8 *msg, s32 len, s32 b);
s32 func_020e1324(const void *a, const void *b, u32 n);
BOOL func_020ad14c(Sock_020ae138 *s, u32 ip, u16 port, u8 *msg, s32 len, BOOL *handled);
BOOL func_020aeb04(Sock_020ae138 *s, u32 ip, u16 port);
s32 func_020ad1d0(Sock_020ae138 *s, Conn_020ae138 **c, u32 ip, u16 port);
BOOL func_020aeaf4(Conn_020ae138 *c);
BOOL func_020ad8c4(Conn_020ae138 *c, u8 *msg, s32 len);
BOOL func_020ade6c(Conn_020ae138 *c, u8 type, u8 *msg, s32 len);
BOOL func_020ae0c8(Conn_020ae138 *c, u8 type, u8 *msg, s32 len);

BOOL func_020ae138(Sock_020ae138 *s, u8 *msg, s32 len, u32 ip, u16 port) {
    Conn_020ae138 *conn;
    BOOL handled;
    s32 hlen;
    u8 *hdr;
    BOOL magic;
    s32 r;

    hlen = len - s->hdrLen;
    hdr = msg + s->hdrLen;
    conn = func_020aec04(s, ip, port);
    if (s->dumpCb != NULL) {
        if (!func_020ad0c0(s, conn, ip, port, 0, msg, len, 0))
            return FALSE;
    }
    if (hlen > 2 && func_020e1324(hdr, data_02111720, 2) == 0)
        magic = TRUE;
    else
        magic = FALSE;
    if (conn == NULL) {
        if (!func_020ad14c(s, ip, port, msg, len, &handled))
            return FALSE;
        if (handled)
            return TRUE;
        if (!(magic && hdr[2] == 1)) {
            if (!(magic && hdr[2] == 0x68)) {
                if (!func_020aeb04(s, ip, port))
                    return FALSE;
            }
            return TRUE;
        }
        if (!s->accepting)
            return TRUE;
        r = func_020ad1d0(s, &conn, ip, port);
        if (r != 0) {
            if (r != 5) {
                if (!func_020aeb04(s, ip, port))
                    return FALSE;
            }
            return TRUE;
        }
    }
    if (conn->state == 7) {
        if (!(magic && hdr[2] == 0x68)) {
            if (!func_020aeaf4(conn))
                return FALSE;
        }
        return TRUE;
    }
    if (magic && hlen >= 4 && func_020e1324(hdr + 2, data_02111720, 2) == 0) {
        hdr += 2;
        len -= 2;
        msg[3] = msg[1];
        msg[2] = msg[0];
        msg += 2;
        magic = FALSE;
    }
    if (!magic) {
        if (conn->state < 5) {
            if (!func_020ad14c(s, ip, port, msg, len, &handled))
                return FALSE;
        } else {
            if (!func_020ad8c4(conn, msg, len))
                return FALSE;
        }
        return TRUE;
    }
    if ((s32)hdr[2] < 8) {
        if (func_020ade6c(conn, hdr[2], msg, len))
            return TRUE;
        return FALSE;
    }
    if (func_020ae0c8(conn, hdr[2], msg, len))
        return TRUE;
    return FALSE;
}

#pragma thumb reset
