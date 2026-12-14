#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x100];
    s32 f100;               /* 0x100 */
    u8 pad104[0x5d4 - 0x104];
    struct Item_020a7464 *ops; /* 0x5d4 */
} Conn_020a7464;

typedef struct {
    void *func;
    void *param;
} Cb_020a7464;

typedef struct Op_020a7464 {
    u8 pad0[0xc];
    Cb_020a7464 cb;         /* 0x0c */
} Op_020a7464;

typedef struct Item_020a7464 {
    s32 type;               /* 0x00 */
    u8 pad4[0x10 - 4];
    s32 id;                 /* 0x10 */
    u8 pad14[0x4c - 0x14];
    struct Item_020a7464 *next; /* 0x4c */
} Item_020a7464;

typedef struct {
    u8 pad0[0x1c];
    char *f1c;
} Prof_020a7464;

typedef struct {
    char *nick;             /* 0x00 */
    char *uniquenick;       /* 0x04 */
    char *email;            /* 0x08 */
    char *firstname;        /* 0x0c */
    char *lastname;         /* 0x10 */
    char *homepage;         /* 0x14 */
    s32 icquin;             /* 0x18 */
    char zipcode[0xb];      /* 0x1c */
    char countrycode[3];    /* 0x27 */
    u8 pad2a[2];
    float longitude;          /* 0x2c */
    float latitude;           /* 0x30 */
    char place[0x80];       /* 0x34 */
    s32 day;                /* 0xb4 */
    s32 month;              /* 0xb8 */
    s32 year;               /* 0xbc */
    s32 sex;                /* 0xc0 */
    s32 publicmask;         /* 0xc4 */
    char *aimname;          /* 0xc8 */
    s32 pic;                /* 0xcc */
    s32 occupationid;       /* 0xd0 */
    s32 industryid;         /* 0xd4 */
    s32 incomeid;           /* 0xd8 */
    s32 marriedid;          /* 0xdc */
    s32 childcount;         /* 0xe0 */
    s32 interests1;         /* 0xe4 */
    s32 ownership1;         /* 0xe8 */
    s32 conntypeid;         /* 0xec */
} Info_020a7464;

typedef struct {
    s32 f0;
    s32 f4;
} Arg_020a7464;

extern char data_0211091c[];
extern char data_02110924[];
extern char data_02110954[];
extern char data_02110960[];
extern char data_02110968[];
extern char data_02110978[];
extern char data_02110980[];
extern char data_0211098c[];
extern char data_02110998[];
extern char data_021109a4[];
extern char data_021109b0[];
extern char data_021109bc[];
extern char data_021109cc[];
extern char data_021109d4[];
extern char data_021109dc[];
extern char data_021109e4[];
extern char data_021109f0[];
extern char data_021109f8[];
extern char data_02110a00[];
extern char data_02110a08[];
extern char data_02110a10[];
extern char data_02110a18[];
extern char data_02110a20[];
extern char data_02110a28[];
extern char data_02110a30[];
extern char data_02110a38[];
extern char data_02110a40[];
extern char data_02110a48[];
extern char data_02110a50[];
extern char data_02110a58[];

BOOL func_020abc18(Conn_020a7464 **c, char *in, s32 a);
BOOL func_020abca8(char *in, const char *key, char *out, s32 n);
s32 func_020e392c(const char *a, const char *b, u32 n);
s32 func_020e49ac(const char *s);
double func_020e4444(const char *s);
void func_020abe6c(Conn_020a7464 **c, s32 code, const char *msg);
void func_020abe88(Conn_020a7464 **c, const char *msg);
void func_020a5dac(Conn_020a7464 **c, s32 err, s32 fatal);
void func_020a9d04(Conn_020a7464 **c, s32 pid, Prof_020a7464 **out);
s32 func_020a7218(Conn_020a7464 **c, s32 v, s32 *day, s32 *month, s32 *year);
Prof_020a7464 *func_020a9c94(Conn_020a7464 **c, s32 pid);
void func_0209c69c(void *p);
char *func_0209c140(const char *s);
void func_020a8480(Conn_020a7464 **c, Prof_020a7464 *p, Info_020a7464 *info);
void *func_0209c67c(u32 size);
void func_020a7264(Info_020a7464 *info, void *out);
s32 func_020a5e08(Conn_020a7464 **c, Cb_020a7464 cb, void *arg, Op_020a7464 *op, s32 type);
void func_020a8c10(Conn_020a7464 **c, Op_020a7464 *op);

#define PARSE_ERR(msg)                          \
    do {                                        \
        func_020abe6c(conn, 1, msg);            \
        func_020a5dac(conn, 3, 1);              \
        return 3;                               \
    } while (0)

#define READ_INT(key, field)                                    \
    if (!func_020abca8(input, key, buf, 0x40))                  \
        info.field = 0;                                         \
    else                                                        \
        info.field = func_020e49ac(buf);

#define READ_STR(key, field, n)                                 \
    if (!func_020abca8(input, key, info.field, n))              \
        info.field[0] = '\0';

s32 func_020a7464(Conn_020a7464 **conn, Op_020a7464 *op, char *input) {
    Info_020a7464 info;
    char homepage[0x4c];
    char buf[0x40];
    char nick[0x1f];
    char uniquenick[0x15];
    char email[0x33];
    char firstname[0x1f];
    char lastname[0x1f];
    char aimname[0x33];
    Prof_020a7464 *profile;
    Cb_020a7464 cb;
    Conn_020a7464 *o = *conn;
    s32 pid;
    BOOL found;
    Item_020a7464 *it;
    s32 r;

    if (func_020abc18(conn, input, 1))
        return 4;
    if (func_020e392c(input, data_0211091c, 4))
        PARSE_ERR(data_02110924);
    if (!func_020abca8(input, data_02110954, buf, 0x40))
        PARSE_ERR(data_02110924);
    pid = func_020e49ac(buf);
    func_020a9d04(conn, pid, &profile);

    __clear(&info, sizeof(info));
    info.nick = nick;
    info.uniquenick = uniquenick;
    info.email = email;
    info.firstname = firstname;
    info.lastname = lastname;
    info.homepage = homepage;
    info.aimname = aimname;

    READ_STR(data_02110960, nick, 0x1f)
    READ_STR(data_02110968, uniquenick, 0x15)
    READ_STR(data_02110978, email, 0x33)
    READ_STR(data_02110980, firstname, 0x1f)
    READ_STR(data_0211098c, lastname, 0x1f)
    if (!func_020abca8(input, data_02110998, buf, 0x40))
        info.icquin = -1;
    else
        info.icquin = func_020e49ac(buf);
    READ_STR(data_021109a4, homepage, 0x4c)
    READ_STR(data_021109b0, zipcode, 0xb)
    READ_STR(data_021109bc, countrycode, 3)
    if (!func_020abca8(input, data_021109cc, buf, 0x40))
        info.longitude = 0;
    else
        info.longitude = (float)func_020e4444(buf);
    if (!func_020abca8(input, data_021109d4, buf, 0x40))
        info.latitude = 0;
    else
        info.latitude = (float)func_020e4444(buf);
    READ_STR(data_021109dc, place, 0x80)
    if (!func_020abca8(input, data_021109e4, buf, 0x40)) {
        info.day = 0;
        info.month = 0;
        info.year = 0;
    } else {
        r = func_020a7218(conn, func_020e49ac(buf), &info.day, &info.month, &info.year);
        if (r != 0)
            return r;
    }
    if (!func_020abca8(input, data_021109f0, buf, 0x40))
        info.sex = 0x502;
    else if (buf[0] == '0')
        info.sex = 0x500;
    else if (buf[0] == '1')
        info.sex = 0x501;
    else
        info.sex = 0x502;
    if (!func_020abca8(input, data_021109f8, buf, 0x40))
        info.publicmask = -1;
    else
        info.publicmask = func_020e49ac(buf);
    READ_STR(data_02110a00, aimname, 0x33)
    READ_INT(data_02110a08, pic)
    READ_INT(data_02110a10, occupationid)
    READ_INT(data_02110a18, industryid)
    READ_INT(data_02110a20, incomeid)
    READ_INT(data_02110a28, marriedid)
    READ_INT(data_02110a30, childcount)
    READ_INT(data_02110a38, interests1)
    READ_INT(data_02110a40, ownership1)
    READ_INT(data_02110a48, conntypeid)
    if (!func_020abca8(input, data_02110a50, buf, 0x40))
        PARSE_ERR(data_02110924);

    found = o->f100;
    for (it = o->ops; it != NULL; it = it->next) {
        if (it->id == pid && it->type == 0x65) {
            if (profile == NULL)
                profile = func_020a9c94(conn, pid);
            it->type = 0x66;
            found = TRUE;
        }
    }
    if (profile == NULL && o->f100 != 0)
        profile = func_020a9c94(conn, pid);
    if (found) {
        func_0209c69c(profile->f1c);
        profile->f1c = NULL;
        profile->f1c = func_0209c140(buf);
    }
    if (o->f100 != 0)
        func_020a8480(conn, profile, &info);

    cb = op->cb;
    if (cb.func != NULL) {
        Arg_020a7464 *arg = (Arg_020a7464 *)func_0209c67c(0x204);
        if (arg == NULL) {
            func_020abe88(conn, data_02110a58);
            return 1;
        }
        func_020a7264(&info, arg);
        arg->f0 = 0;
        arg->f4 = pid;
        r = func_020a5e08(conn, cb, arg, op, 0);
        if (r != 0)
            return r;
    }
    func_020a8c10(conn, op);
    return 0;
}

#pragma thumb reset
