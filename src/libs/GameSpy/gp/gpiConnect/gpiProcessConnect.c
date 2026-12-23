#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char err[0x100];        /* 0x000 */
    s32 f100;               /* 0x100 */
    u8 pad104[0x110 - 0x104];
    char nick[0x1f];        /* 0x110 */
    char uniq[0x15];        /* 0x12f */
    char email[0x33];       /* 0x144 */
    u8 pad177[0x198 - 0x177];
    s32 f198;               /* 0x198 */
    s32 f19c;               /* 0x19c */
    s32 f1a0;               /* 0x1a0 */
    s32 f1a4;               /* 0x1a4 */
    u8 pad1a8[0x1f4 - 0x1a8];
    s32 f1f4;               /* 0x1f4 */
    u8 pad1f8[0x5b8 - 0x1f8];
    s32 f5b8;               /* 0x5b8 */
    u8 pad5bc[0x610 - 0x5bc];
    char f610[0x19];        /* 0x610 */
} Conn_020a69c4;

typedef struct {
    char f0[0x80];          /* 0x00 */
    char f80[0x21];         /* 0x80 */
    char fa1[0x21];         /* 0xa1 */
    char fc2[0x242];        /* 0xc2 */
    s32 f304;               /* 0x304 */
} Login_020a69c4;

typedef struct {
    void *func;
    void *param;
} Cb_020a69c4;

typedef struct {
    u8 pad0[4];
    Login_020a69c4 *data;   /* 0x04 */
    u8 pad8[4];
    Cb_020a69c4 cb;         /* 0x0c */
    s32 state;              /* 0x14 */
} Op_020a69c4;

typedef struct {
    s32 f0;
    s32 f4;
    char f8[0x18];
} Arg_020a69c4;

typedef struct {
    s32 f0;
    s32 f4;
} Res_020a69c4;

extern char data_02110810[];
extern char data_02110818[];
extern char data_02110820[];
extern char data_02110710[];
extern char data_02110850[];
extern char data_02110744[];
extern char data_02110858[];
extern char data_02110750[];
extern char data_02110888[];
extern char data_02110890[];
extern char data_02110728[];
extern char data_0211089c[];
extern char data_021106ac[];
extern char data_021106b0[];
extern char data_021106b4[];
extern char data_021106bc[];
extern char data_021106c4[];
extern char data_021106d4[];
extern char data_021108a4[];
extern char data_021108ac[];
extern char data_0211069c[];

BOOL gpiCheckForError(Conn_020a69c4 **c, char *in, s32 a);
BOOL gpiValueForKey(char *in, const char *key, char *out, s32 n);
void gpiRemoveProfileByID(Conn_020a69c4 **c, s32 id);
s32 atoi(const char *s);
void gpiSetError(Conn_020a69c4 **c, s32 code, const char *msg);
void gpiSetErrorString(Conn_020a69c4 **c, const char *msg);
void gpiCallErrorCallback(Conn_020a69c4 **c, s32 err, s32 fatal);
s32 strncmp(const char *a, const char *b, u32 n);
s32 gpiSendNewuser(Conn_020a69c4 **c, Login_020a69c4 *l);
s32 gpiSendLogin(Conn_020a69c4 **c, Login_020a69c4 *l);
void OS_SPrintf(char *dst, const char *fmt, ...);
u32 strlen(const char *s);
void MD5Digest(const char *in, u32 len, char *out);
s32 memcmp(const void *a, const void *b, u32 n);
Res_020a69c4 *gpiProfileListAdd(Conn_020a69c4 **c, s32 id);
void *gsimalloc(u32 size);
void memset(void *dst, s32 c, u32 n);
void strzcpy(char *dst, const char *src, u32 n);
s32 gpiAddCallback(Conn_020a69c4 **c, Cb_020a69c4 cb, void *arg, Op_020a69c4 *op, s32 type);
void gpiRemoveOperation(Conn_020a69c4 **c, Op_020a69c4 *op);

void *__memcpy(void *d, const void *s, u32 n);

#define PARSE_ERR(msg)                          \
    do {                                        \
        gpiSetError(conn, 1, msg);            \
        gpiCallErrorCallback(conn, 3, 1);              \
        return 3;                               \
    } while (0)

s32 gpiProcessConnect(Conn_020a69c4 **conn, Op_020a69c4 *op, char *input) {
    char buf[0x200];
    char user[0x52];
    char resp[0x21];
    char uniq[0x15];
    char partner[0xb];
    Cb_020a69c4 cb;
    Arg_020a69c4 *arg;
    char *s;
    Login_020a69c4 *l;
    s32 r;
    Conn_020a69c4 *o = *conn;

    if (gpiCheckForError(conn, input, 0)) {
        s32 code = o->f5b8;
        if (code == 0x106 && o->f1a0 != 0) {
            gpiRemoveProfileByID(conn, o->f1a0);
            o->f19c = 0;
            o->f1a0 = 0;
        } else if (code == 0x201 && gpiValueForKey(input, data_02110810, buf, 0x200)) {
            o->f1a0 = atoi(buf);
        }
        gpiSetError(conn, o->f5b8, o->err);
        gpiCallErrorCallback(conn, 4, 1);
        return 4;
    }

    l = op->data;
    switch (op->state) {
    case 1:
        if (strncmp(input, data_02110818, 5))
            PARSE_ERR(data_02110820);
        if (!gpiValueForKey(input, data_02110710, l->f0, 0x80))
            PARSE_ERR(data_02110820);
        if (l->f304 != 0) {
            r = gpiSendNewuser(conn, l);
            if (r != 0)
                return r;
            op->state = 3;
        } else {
            r = gpiSendLogin(conn, l);
            if (r != 0)
                return r;
            op->state = 2;
        }
        break;
    case 3:
        if (strncmp(input, data_02110850, 5))
            PARSE_ERR(data_02110820);
        if (!gpiValueForKey(input, data_02110744, buf, 0x200))
            PARSE_ERR(data_02110858);
        o->f19c = atoi(buf);
        if (!gpiValueForKey(input, data_02110750, buf, 0x200))
            PARSE_ERR(data_02110858);
        o->f1a0 = atoi(buf);
        r = gpiSendLogin(conn, l);
        if (r != 0)
            return r;
        op->state = 2;
        break;
    case 2:
        if (strncmp(input, data_02110888, 5))
            PARSE_ERR(data_02110820);
        if (!gpiValueForKey(input, data_02110890, buf, 0x200))
            PARSE_ERR(data_02110858);
        o->f198 = atoi(buf);
        if (!gpiValueForKey(input, data_02110744, buf, 0x200))
            PARSE_ERR(data_02110858);
        o->f19c = atoi(buf);
        if (!gpiValueForKey(input, data_02110750, buf, 0x200))
            PARSE_ERR(data_02110858);
        o->f1a0 = atoi(buf);
        if (!gpiValueForKey(input, data_02110728, uniq, 0x15))
            uniq[0] = '\0';
        if (!gpiValueForKey(input, data_0211089c, o->f610, 0x19))
            o->f610[0] = '\0';
        if (o->f1a4 != 0)
            OS_SPrintf(partner, data_021106ac, o->f1a4);
        else
            __memcpy(partner, data_021106b0, 1);
        if (l->fc2[0] != '\0') {
            s = l->fc2;
        } else if (o->uniq[0] != '\0') {
            OS_SPrintf(user, data_021106b4, partner, o->uniq);
            s = user;
        } else {
            OS_SPrintf(user, data_021106bc, partner, o->nick, o->email);
            s = user;
        }
        OS_SPrintf(buf, data_021106c4, l->fa1, data_021106d4, s, l->f0, l->f80, l->fa1);
        MD5Digest(buf, strlen(buf), resp);
        if (!gpiValueForKey(input, data_021108a4, buf, 0x200))
            PARSE_ERR(data_02110858);
        if (memcmp(resp, buf, 0x20)) {
            gpiSetError(conn, 0x108, data_021108ac);
            gpiCallErrorCallback(conn, 3, 1);
            return 3;
        }
        if (o->f100 != 0) {
            Res_020a69c4 *res = gpiProfileListAdd(conn, o->f1a0);
            res->f0 = o->f1a0;
            res->f4 = o->f19c;
        }
        o->f1f4 = 3;
        cb = op->cb;
        if (cb.func != NULL) {
            arg = (Arg_020a69c4 *)gsimalloc(sizeof(Arg_020a69c4));
            if (arg == NULL) {
                gpiSetErrorString(conn, data_0211069c);
                return 1;
            }
            memset(arg, 0, 0x20);
            arg->f4 = o->f1a0;
            arg->f0 = 0;
            strzcpy(arg->f8, uniq, 0x15);
            r = gpiAddCallback(conn, cb, arg, op, 0);
            if (r != 0)
                return r;
        }
        gpiRemoveOperation(conn, op);
        break;
    }
    return 0;
}

#pragma thumb reset
