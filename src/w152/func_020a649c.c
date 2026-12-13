#include <nitro/types.h>
#include "w97/gpi.h"

#pragma thumb on

typedef struct {
    u8 pad0[0x100];
    s32 f100;           /* 0x100 */
    u8 pad104[0x10c - 0x104];
    s32 f10c;           /* 0x10c */
    char nick[0x1f];    /* 0x110 */
    char uniq[0x15];    /* 0x12f */
    char email[0x33];   /* 0x144 */
    char pass[0x25];    /* 0x177 */
    s32 f19c;           /* 0x19c */
    s32 f1a0;           /* 0x1a0 */
    s32 f1a4;           /* 0x1a4 */
    u8 pad1a8[0x210 - 0x1a8];
    W97Buf out;         /* 0x210 */
    u8 pad220[0x230 - 0x220];
    u16 port;           /* 0x230 */
    u8 pad232[0x608 - 0x232];
    s32 f608;           /* 0x608 */
    s32 f60c;           /* 0x60c */
    u8 pad610[0x62c - 0x610];
    s32 f62c;           /* 0x62c */
} Conn_020a649c;

typedef struct {
    char f0[0x80];      /* 0x00 */
    char f80[0x21];     /* 0x80 */
    char fa1[0x21];     /* 0xa1 */
    char fc2[0x100];    /* 0xc2 */
    char f1c2[0x20];    /* 0x1c2 */
} Login_020a649c;

typedef struct {
    s32 f0;
    s32 f4;
} Res_020a649c;

extern char data_021106ac[];
extern char data_021106b0[];
extern char data_021106b4[];
extern char data_021106bc[];
extern char data_021106c4[];
extern char data_021106d4[];
extern char data_02110708[];
extern char data_02110710[];
extern char data_0211071c[];
extern char data_02110728[];
extern char data_02110738[];
extern char data_02110740[];
extern char data_02110744[];
extern char data_02110750[];
extern char data_0211075c[];
extern char data_02110768[];
extern char data_02110774[];
extern char data_02110780[];
extern char data_02110788[];
extern char data_02110794[];
extern char data_02120e64[];
extern char data_021107a0[];
extern char data_021107b0[];
extern char data_021107c0[];
extern char data_021107c8[];
extern char data_021107d0[];

void func_020a6098(char *buf, s32 n);
u32 func_020e378c(const char *s);
void func_0209bcbc(const char *in, u32 len, char *out);
void func_020d680c(char *dst, const char *fmt, ...);
void func_020a9e44(Conn_020a649c **c, char *a, char *b, Res_020a649c **out);
char *func_020e37a0(char *d, const char *s);

typedef struct { char c; } C1_020a649c;

static inline void Copy1_020a649c(char *d, const char *s) {
    *(C1_020a649c *)d = *(const C1_020a649c *)s;
}

void *__memcpy(void *d, const void *s, u32 n);
s32 func_020a649c(Conn_020a649c **conn, Login_020a649c *l) {
    char buf[0x200];
    char user[0x52];
    char resp[0x21];
    char partner[0xb];
    Res_020a649c *res;
    Conn_020a649c *o = *conn;
    char *s;

    func_020a6098(l->f80, 0x20);
    if (l->f1c2[0] != '\0')
        s = l->f1c2;
    else
        s = o->pass;
    func_0209bcbc(s, func_020e378c(s), l->fa1);
    if (o->f1a4 != 0)
        func_020d680c(partner, data_021106ac, o->f1a4);
    else
        __memcpy(partner, data_021106b0, 1);
    if (l->fc2[0] != '\0') {
        s = l->fc2;
    } else {
        if (o->uniq[0] != '\0') {
            func_020d680c(user, data_021106b4, partner, o->uniq);
            s = user;
        } else {
            func_020d680c(user, data_021106bc, partner, o->nick, o->email);
            s = user;
        }
    }
    func_020d680c(buf, data_021106c4, l->fa1, data_021106d4, s, l->f80, l->f0, l->fa1);
    func_0209bcbc(buf, func_020e378c(buf), resp);
    if (o->f100 != 0) {
        func_020a9e44(conn, o->nick, o->email, &res);
        if (res != NULL) {
            o->f19c = res->f4;
            o->f1a0 = res->f0;
        }
    }
    func_020a57e0(conn, &o->out, data_02110708);
    func_020a57e0(conn, &o->out, data_02110710);
    func_020a57e0(conn, &o->out, l->f80);
    if (l->fc2[0] != '\0') {
        func_020a57e0(conn, &o->out, data_0211071c);
        func_020a57e0(conn, &o->out, l->fc2);
    } else if (o->uniq[0] != '\0') {
        func_020a57e0(conn, &o->out, data_02110728);
        func_020a57e0(conn, &o->out, o->uniq);
    } else {
        func_020a57e0(conn, &o->out, data_02110738);
        func_020a57e0(conn, &o->out, o->nick);
        func_020a57e0(conn, &o->out, data_02110740);
        func_020a57e0(conn, &o->out, o->email);
    }
    if (o->f19c != 0) {
        func_020a57e0(conn, &o->out, data_02110744);
        func_020a57fc(conn, &o->out, o->f19c);
    }
    if (o->f1a0 != 0) {
        func_020a57e0(conn, &o->out, data_02110750);
        func_020a57fc(conn, &o->out, o->f1a0);
    }
    func_020a57e0(conn, &o->out, data_0211075c);
    func_020a57fc(conn, &o->out, o->f1a4);
    func_020a57e0(conn, &o->out, data_02110768);
    func_020a57e0(conn, &o->out, resp);
    if (o->f10c == 1)
        func_020a57e0(conn, &o->out, data_02110774);
    func_020a57e0(conn, &o->out, data_02110780);
    func_020a57fc(conn, &o->out, o->port);
    func_020a57e0(conn, &o->out, data_02110788);
    func_020a57fc(conn, &o->out, o->f608);
    func_020a57e0(conn, &o->out, data_02110794);
    func_020a57e0(conn, &o->out, data_02120e64);
    func_020a57e0(conn, &o->out, data_021107a0);
    func_020a57fc(conn, &o->out, o->f60c);
    func_020a57e0(conn, &o->out, data_021107b0);
    func_020a57fc(conn, &o->out, 3);
    func_020a57e0(conn, &o->out, data_021107c0);
    func_020a57fc(conn, &o->out, o->f62c);
    func_020a57e0(conn, &o->out, data_021107c8);
    func_020a57e0(conn, &o->out, data_021107d0);
    return 0;
}

#pragma thumb reset
