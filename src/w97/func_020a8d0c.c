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

s32 func_020a963c(Conn_020a8d0c **c, Op_020a8d0c *op);
void func_0209e4e8(u32 ip, u16 port, s32 *state);
BOOL func_020a9d04(Conn_020a8d0c **c, s32 pid, Prof_020a8d0c **out);
void func_0209c69c(void *p);
BOOL func_020a9f54(Prof_020a8d0c *p);
void func_020a9dfc(Conn_020a8d0c **c, Prof_020a8d0c *p);
s32 func_020a9604(Conn_020a8d0c **c, Op_020a8d0c *op);
s32 func_020a5bc8(Conn_020a8d0c **c, u32 ip, u16 port, W97Buf *b, s32 *closed, s32 a);

s32 func_020a8d0c(Conn_020a8d0c **conn, Op_020a8d0c *op) {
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
        func_0209c578(1, 3, 0x1f, data_02110cc0, op->pid);
        r = func_020a963c(conn, op);
        if (r != 0)
            return r;
        break;
    case 0x67:
        func_0209e4e8(op->ip, op->port, &state);
        if (state != 1)
            break;
        last = TRUE;
        if (!func_020a9d04(conn, op->pid, &prof)) {
            func_020abe88((W97Conn **)conn, data_02110cec);
            return 3;
        }
        func_020a57e0(conn, &op->buf, data_02110d08);
        func_020a57e0(conn, &op->buf, data_02110d10);
        func_020a57fc(conn, &op->buf, o->f1a0);
        func_020a57e0(conn, &op->buf, data_02110d18);
        func_020a57e0(conn, &op->buf, o->nick);
        func_020a57e0(conn, &op->buf, data_02110d20);
        func_020a57e0(conn, &op->buf, prof->sig);
        func_020a57e0(conn, &op->buf, data_02110d28);
        for (it = o->ops; it != NULL; it = it->next) {
            if (it->pid == op->pid && it != op && it->type <= 0x67)
                last = FALSE;
        }
        if (last) {
            func_0209c69c(prof->sig);
            prof->sig = NULL;
            if (func_020a9f54(prof))
                func_020a9dfc(conn, prof);
        }
        op->type = 0x68;
        break;
    case 0x68:
        if (op->data != NULL)
            str = func_020e3a28(op->data, data_02110d28);
        if (str == NULL)
            break;
        *str = '\0';
        str = op->data;
        if (func_020e392c(str, data_02110d30, 7) == 0) {
            if (++op->tries > 1) {
                func_020abe88((W97Conn **)conn, data_02110d38);
                return 3;
            }
            r = func_020a9604(conn, op);
            if (r != 0)
                return r;
        } else if (func_020e392c(str, data_02110d5c, 6) != 0) {
            func_020abe88((W97Conn **)conn, data_02110d64);
            return 3;
        }
        op->type = 0x69;
        op->f24 = 0;
        break;
    }
    if (op->buf.len > 0) {
        r = func_020a5bc8(conn, op->ip, op->port, &op->buf, &closed, 1);
        if (closed || r != 0)
            op->type = 0x6a;
    }
    return 0;
}

#pragma thumb reset
