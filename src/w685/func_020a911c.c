#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *cb;
    void *param;
} Cb_020a911c;

typedef struct {
    u8 pad0[0x1c0];
    Cb_020a911c cbs[2];     /* 0x1c0 */
} GP_020a911c;

typedef struct {
    char *data;
    s32 cap;
    s32 len;
    s32 pos;
} Buf_020a911c;

typedef struct {
    s32 state;              /* 0x00 */
    u8 pad4[4];
    u32 ip;                 /* 0x08 */
    u16 port;               /* 0x0c */
    u8 padE[2];
    s32 profile;            /* 0x10 */
    s32 timeout;            /* 0x14 */
    u8 pad18[4];
    Buf_020a911c in;        /* 0x1c */
    Buf_020a911c out;       /* 0x2c */
} Peer_020a911c;

typedef struct {
    s32 profile;
    s32 time;
    char *msg;
} Arg_020a911c;

extern char data_02110d8c[];
extern char data_02110d9c[];

int func_020a5bc8(GP_020a911c **p, u32 ip, u16 port, Buf_020a911c *b, s32 *err, int f);
int func_020a90a4(GP_020a911c **p, Peer_020a911c *c);
s32 func_0209c0c0(s32 a);
int func_020a5cc0(GP_020a911c **p, Buf_020a911c *b, char **body, s32 *code, s32 *size);
void *func_0209c67c(u32 size);
void func_020abe88(GP_020a911c **p, const char *msg);
char *func_0209c140(const char *s);
int func_020a5e08(GP_020a911c **p, Cb_020a911c cb, void *arg, void *op, s32 type);
int func_020a5120(GP_020a911c **p, s32 a1, s32 a2, const char *a3, s32 a4, s32 a5);
int func_020a5214(GP_020a911c **p, Peer_020a911c *c, char *body);
int func_020a5268(GP_020a911c **p, Peer_020a911c *c, char *body);
void func_020aba80(GP_020a911c **p, Peer_020a911c *c, s32 code, char *data, char *body, s32 size);
void func_020a5d7c(GP_020a911c **p, Buf_020a911c *b);
void func_0209e4e8(u32 ip, u16 port, s32 *st);

int func_020a911c(GP_020a911c **p, Peer_020a911c *c) {
    s32 st;
    s32 err;
    Cb_020a911c cb1;
    char *body;
    s32 code;
    s32 size;
    Cb_020a911c cb5;
    GP_020a911c *o;
    Arg_020a911c *arg;
    int r;

    o = *p;
    if (c == NULL)
        return 3;
    if (c->out.len != 0) {
        r = func_020a5bc8(p, c->ip, c->port, &c->out, &err, 1);
        if (err != 0 || r != 0) {
            c->state = 0x6a;
            return 0;
        }
    }
    if (c->out.len == 0) {
        r = func_020a90a4(p, c);
        if (r != 0)
            return r;
        if (c->state == 0x6a)
            return 0;
    }
    if (c->in.len > 0)
        c->timeout = func_0209c0c0(0) + 10000;
    do {
        r = func_020a5cc0(p, &c->in, &body, &code, &size);
        if (r != 0)
            return r;
        if (body != NULL) {
            switch (code) {
            case 1:
                cb1.cb = o->cbs[0].cb;
                cb1.param = o->cbs[0].param;
                if (cb1.cb != NULL) {
                    arg = func_0209c67c(0xc);
                    if (arg == NULL) {
                        func_020abe88(p, data_02110d8c);
                        return 1;
                    }
                    arg->profile = c->profile;
                    arg->msg = func_0209c140(body);
                    arg->time = func_0209c0c0(0);
                    r = func_020a5e08(p, cb1, arg, NULL, 2);
                    if (r != 0)
                        return r;
                }
                break;
            case 5:
                cb5.cb = o->cbs[1].cb;
                cb5.param = o->cbs[1].param;
                if (cb5.cb != NULL) {
                    arg = func_0209c67c(0xc);
                    if (arg == NULL) {
                        func_020abe88(p, data_02110d8c);
                        return 1;
                    }
                    arg->profile = c->profile;
                    arg->msg = func_0209c140(body);
                    arg->time = func_0209c0c0(0);
                    r = func_020a5e08(p, cb5, arg, NULL, 2);
                    if (r != 0)
                        return r;
                }
                break;
            case 0x66:
                func_020a5120(p, c->profile, 0x67, data_02110d9c, 0, 0);
                break;
            case 0x68:
                r = func_020a5214(p, c, body);
                if (r != 0)
                    return r;
                break;
            case 0x69:
                r = func_020a5268(p, c, body);
                if (r != 0)
                    return r;
                break;
            case 0xc8:
            case 0xc9:
            case 0xca:
            case 0xcb:
            case 0xcc:
            case 0xcd:
            case 0xce:
            case 0xcf:
            case 0xd0:
                func_020aba80(p, c, code, c->in.data, body, size);
                break;
            }
            func_020a5d7c(p, &c->in);
        }
    } while (body != NULL);
    func_0209e4e8(c->ip, c->port, &st);
    if (st == 3)
        c->state = 0x6a;
    return 0;
}

#pragma thumb reset
