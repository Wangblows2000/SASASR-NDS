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
extern char __GSIACGamename[];
extern char data_021107a0[];
extern char data_021107b0[];
extern char data_021107c0[];
extern char data_021107c8[];
extern char data_021107d0[];

void randomString(char *buf, s32 n);
u32 strlen(const char *s);
void MD5Digest(const char *in, u32 len, char *out);
void OS_SPrintf(char *dst, const char *fmt, ...);
void gpiFindProfileByUser(Conn_020a649c **c, char *a, char *b, Res_020a649c **out);
char *strcpy(char *d, const char *s);

typedef struct { char c; } C1_020a649c;

static inline void Copy1_020a649c(char *d, const char *s) {
    *(C1_020a649c *)d = *(const C1_020a649c *)s;
}

void *__memcpy(void *d, const void *s, u32 n);
s32 gpiSendLogin(Conn_020a649c **conn, Login_020a649c *l) {
    char buf[0x200];
    char user[0x52];
    char resp[0x21];
    char partner[0xb];
    Res_020a649c *res;
    Conn_020a649c *o = *conn;
    char *s;

    randomString(l->f80, 0x20);
    if (l->f1c2[0] != '\0')
        s = l->f1c2;
    else
        s = o->pass;
    MD5Digest(s, strlen(s), l->fa1);
    if (o->f1a4 != 0)
        OS_SPrintf(partner, data_021106ac, o->f1a4);
    else
        __memcpy(partner, data_021106b0, 1);
    if (l->fc2[0] != '\0') {
        s = l->fc2;
    } else {
        if (o->uniq[0] != '\0') {
            OS_SPrintf(user, data_021106b4, partner, o->uniq);
            s = user;
        } else {
            OS_SPrintf(user, data_021106bc, partner, o->nick, o->email);
            s = user;
        }
    }
    OS_SPrintf(buf, data_021106c4, l->fa1, data_021106d4, s, l->f80, l->f0, l->fa1);
    MD5Digest(buf, strlen(buf), resp);
    if (o->f100 != 0) {
        gpiFindProfileByUser(conn, o->nick, o->email, &res);
        if (res != NULL) {
            o->f19c = res->f4;
            o->f1a0 = res->f0;
        }
    }
    gpiAppendStringToBuffer(conn, &o->out, data_02110708);
    gpiAppendStringToBuffer(conn, &o->out, data_02110710);
    gpiAppendStringToBuffer(conn, &o->out, l->f80);
    if (l->fc2[0] != '\0') {
        gpiAppendStringToBuffer(conn, &o->out, data_0211071c);
        gpiAppendStringToBuffer(conn, &o->out, l->fc2);
    } else if (o->uniq[0] != '\0') {
        gpiAppendStringToBuffer(conn, &o->out, data_02110728);
        gpiAppendStringToBuffer(conn, &o->out, o->uniq);
    } else {
        gpiAppendStringToBuffer(conn, &o->out, data_02110738);
        gpiAppendStringToBuffer(conn, &o->out, o->nick);
        gpiAppendStringToBuffer(conn, &o->out, data_02110740);
        gpiAppendStringToBuffer(conn, &o->out, o->email);
    }
    if (o->f19c != 0) {
        gpiAppendStringToBuffer(conn, &o->out, data_02110744);
        gpiAppendIntToBuffer(conn, &o->out, o->f19c);
    }
    if (o->f1a0 != 0) {
        gpiAppendStringToBuffer(conn, &o->out, data_02110750);
        gpiAppendIntToBuffer(conn, &o->out, o->f1a0);
    }
    gpiAppendStringToBuffer(conn, &o->out, data_0211075c);
    gpiAppendIntToBuffer(conn, &o->out, o->f1a4);
    gpiAppendStringToBuffer(conn, &o->out, data_02110768);
    gpiAppendStringToBuffer(conn, &o->out, resp);
    if (o->f10c == 1)
        gpiAppendStringToBuffer(conn, &o->out, data_02110774);
    gpiAppendStringToBuffer(conn, &o->out, data_02110780);
    gpiAppendIntToBuffer(conn, &o->out, o->port);
    gpiAppendStringToBuffer(conn, &o->out, data_02110788);
    gpiAppendIntToBuffer(conn, &o->out, o->f608);
    gpiAppendStringToBuffer(conn, &o->out, data_02110794);
    gpiAppendStringToBuffer(conn, &o->out, __GSIACGamename);
    gpiAppendStringToBuffer(conn, &o->out, data_021107a0);
    gpiAppendIntToBuffer(conn, &o->out, o->f60c);
    gpiAppendStringToBuffer(conn, &o->out, data_021107b0);
    gpiAppendIntToBuffer(conn, &o->out, 3);
    gpiAppendStringToBuffer(conn, &o->out, data_021107c0);
    gpiAppendIntToBuffer(conn, &o->out, o->f62c);
    gpiAppendStringToBuffer(conn, &o->out, data_021107c8);
    gpiAppendStringToBuffer(conn, &o->out, data_021107d0);
    return 0;
}

#pragma thumb reset
