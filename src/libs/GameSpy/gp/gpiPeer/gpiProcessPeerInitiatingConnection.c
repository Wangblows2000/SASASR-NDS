#include <nitro/types.h>
#include "w97/gpi.h"

#pragma thumb on

typedef struct Op_020a8d0c {
    s32 type;                   /* 0x00 */
    u8 pad4[4];
    u32 ip;                     /* 0x08 */
    u16 port;                   /* 0x0c */
    u8 padE[2];
    s32 pid;                    /* 0x10 */
    u8 pad14[4];
    s32 tries;                  /* 0x18 */
    char *data;                 /* 0x1c */
    u8 pad20[4];
    s32 f24;                    /* 0x24 */
    u8 pad28[4];
    W97Buf buf;                 /* 0x2c */
    u8 pad3c[0x4c - 0x3c];
    struct Op_020a8d0c *next;   /* 0x4c */
} Op_020a8d0c;

typedef struct {
    u8 pad0[0x110];
    char nick[0x90];            /* 0x110 */
    s32 f1a0;                   /* 0x1a0 */
    u8 pad1a4[0x5d4 - 0x1a4];
    Op_020a8d0c *ops;           /* 0x5d4 */
} Conn_020a8d0c;

typedef struct {
    u8 pad0[0x1c];
    char *sig;                  /* 0x1c */
} Prof_020a8d0c;

extern char data_02110cc0[];
extern char data_02110cec[];
extern char data_02110d08[];
extern char data_02110d10[];
extern char data_02110d18[];
extern char data_02110d20[];
extern char data_02110d28[];
extern char data_02110d30[];
extern char data_02110d38[];
extern char data_02110d5c[];
extern char data_02110d64[];

s32 gpiPeerStartConnect(Conn_020a8d0c **c, Op_020a8d0c *op);
void gsUdpEngineGetPeerState(u32 ip, u16 port, s32 *state);
BOOL gpiGetProfile(Conn_020a8d0c **c, s32 pid, Prof_020a8d0c **out);
void gsifree(void *p);
BOOL gpiCanFreeProfile(Prof_020a8d0c *p);
void gpiRemoveProfile(Conn_020a8d0c **c, Prof_020a8d0c *p);
s32 gpiPeerGetSig(Conn_020a8d0c **c, Op_020a8d0c *op);
s32 gpiSendBufferToPeer(Conn_020a8d0c **c, u32 ip, u16 port, W97Buf *b, s32 *closed, s32 a);

s32 gpiProcessPeerInitiatingConnection(Conn_020a8d0c **conn, Op_020a8d0c *op) {
    s32 closed;
    Prof_020a8d0c *prof;
    s32 state;
    Conn_020a8d0c *o = *conn;
    char *str = NULL;
    Op_020a8d0c *it;
    BOOL last;
    s32 r;

    if (op == NULL)
        return 3;
    if (op->type == 0x6a || op->type == 0x64)
        return 3;
    switch (op->type) {
    case 0x65:
        break;
    case 0x66:
        gsDebugFormat(1, 3, 0x1f, data_02110cc0, op->pid);
        r = gpiPeerStartConnect(conn, op);
        if (r != 0)
            return r;
        break;
    case 0x67:
        gsUdpEngineGetPeerState(op->ip, op->port, &state);
        if (state != 1)
            break;
        last = TRUE;
        if (!gpiGetProfile(conn, op->pid, &prof)) {
            gpiSetErrorString((W97Conn **)conn, data_02110cec);
            return 3;
        }
        gpiAppendStringToBuffer(conn, &op->buf, data_02110d08);
        gpiAppendStringToBuffer(conn, &op->buf, data_02110d10);
        gpiAppendIntToBuffer(conn, &op->buf, o->f1a0);
        gpiAppendStringToBuffer(conn, &op->buf, data_02110d18);
        gpiAppendStringToBuffer(conn, &op->buf, o->nick);
        gpiAppendStringToBuffer(conn, &op->buf, data_02110d20);
        gpiAppendStringToBuffer(conn, &op->buf, prof->sig);
        gpiAppendStringToBuffer(conn, &op->buf, data_02110d28);
        for (it = o->ops; it != NULL; it = it->next) {
            if (it->pid == op->pid && it != op && it->type <= 0x67)
                last = FALSE;
        }
        if (last) {
            gsifree(prof->sig);
            prof->sig = NULL;
            if (gpiCanFreeProfile(prof))
                gpiRemoveProfile(conn, prof);
        }
        op->type = 0x68;
        break;
    case 0x68:
        if (op->data != NULL)
            str = strstr(op->data, data_02110d28);
        if (str == NULL)
            break;
        *str = '\0';
        str = op->data;
        if (strncmp(str, data_02110d30, 7) == 0) {
            if (++op->tries > 1) {
                gpiSetErrorString((W97Conn **)conn, data_02110d38);
                return 3;
            }
            r = gpiPeerGetSig(conn, op);
            if (r != 0)
                return r;
        } else if (strncmp(str, data_02110d5c, 6) != 0) {
            gpiSetErrorString((W97Conn **)conn, data_02110d64);
            return 3;
        }
        op->type = 0x69;
        op->f24 = 0;
        break;
    }
    if (op->buf.len > 0) {
        r = gpiSendBufferToPeer(conn, op->ip, op->port, &op->buf, &closed, 1);
        if (closed || r != 0)
            op->type = 0x6a;
    }
    return 0;
}

#pragma thumb reset
