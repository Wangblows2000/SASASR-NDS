#include <nitro/types.h>
#include "base.h"

typedef struct Conn_020a7464 Conn_020a7464;
typedef struct DArrayImplementation DArrayImplementation;
typedef struct GPIBuddyStatus GPIBuddyStatus;
typedef struct GPIBuddyStatusInfo GPIBuddyStatusInfo;
typedef struct GPIBuffer GPIBuffer;
typedef struct GPICallback GPICallback;
typedef struct GPIInfoCache GPIInfoCache;
typedef struct GPIOperation GPIOperation;
typedef struct GPIPeer GPIPeer;
typedef struct GPIPeerOp GPIPeerOp;
typedef struct GPIPeerOpQueue GPIPeerOpQueue;
typedef struct GPIProfile GPIProfile;
typedef struct GTI2Socket GTI2Socket;
typedef struct Info_020a7464 Info_020a7464;

typedef enum GPResult {
    GP_NO_ERROR = 0,
    GP_MEMORY_ERROR = 1,
    GP_PARAMETER_ERROR = 2,
    GP_NETWORK_ERROR = 3,
    GP_SERVER_ERROR = 4
} GPResult;

typedef void (*ArrayElementFreeFn)(void *elem);

struct DArrayImplementation {
    /* 000 */ s32 count;  /* number of elements */
    /* 004 */ s32 capacity;  /* allocated elements */
    /* 008 */ s32 elemsize;  /* 0x08 bytes per element */
    /* 00c */ s32 growby;  /* elements added by ArrayGrow; 0 at creation becomes 8 */
    /* 010 */ ArrayElementFreeFn elemfreefn;  /* called by ArrayFree, ArrayDeleteAt, ArrayReplaceAt; may be NULL */
    /* 014 */ void *list;  /* element data */
};

typedef void *GT2Connection;

typedef void *GPConnection;

typedef void *GT2Socket;

typedef struct DArrayImplementation *DArray;

typedef s32 GPProfile;

typedef s32 GPEnum;

struct GPIBuddyStatus {
    /* 000 */ s32 buddyIndex;
    /* 004 */ s32 status;
    /* 008 */ char *statusString;  /* may be NULL */
    /* 00c */ char *locationString;  /* may be NULL */
    /* 010 */ u32 ip;
    /* 014 */ u16 port;
    /* 016 */ u8 pad_16[2];
    /* 018 */ s32 quietModeFlags;
};

struct GPIBuddyStatusInfo {
    /* 000 */ int buddyIndex;
    /* 004 */ GPEnum statusState;  /* \state\ */
    /* 008 */ char *richStatus;  /* \rstatus\ */
    /* 00c */ char *gameType;  /* \gameType\ */
    /* 010 */ char *gameVariant;  /* \gameVnt\ */
    /* 014 */ char *gameMapName;  /* \gameMn\ */
    /* 018 */ int sessionFlags;  /* \sessflags\ */
    /* 01c */ u32 buddyIp;  /* \bip\, network order */
    /* 020 */ u16 buddyPort;  /* \bport\; 0 = no direct link possible */
    /* 022 */ u8 pad_22[0x2];
    /* 024 */ u32 hostIp;  /* \hostip\ */
    /* 028 */ u32 hostPrivateIp;  /* \hprivip\ */
    /* 02c */ u16 queryPort;  /* \qport\ */
    /* 02e */ u16 hostPort;  /* \hport\ */
    /* 030 */ GPEnum quietModeFlags;  /* \qmodeflags\ */
    /* 034 */ int productId;  /* \product\ */
    /* 038 */ DArray extendedInfoKeys;  /* GPIKey elements, from keys replies */
};

struct GPIBuffer {
    /* 000 */ char *buffer;
    /* 004 */ s32 size;
    /* 008 */ s32 len;
    /* 00c */ s32 pos;
};

struct GPICallback {
    /* 000 */ void (*callback)(void *connection, void *arg, void *param);
    /* 004 */ void *param;
};

typedef s32 GPIBool;

typedef s32 SOCKET;

struct GPIInfoCache {
    /* 000 */ char *nick;
    /* 004 */ char *uniquenick;
    /* 008 */ char *email;
    /* 00c */ char *firstname;
    /* 010 */ char *lastname;
    /* 014 */ char *homepage;
    /* 018 */ int icquin;  /* 18 -1 = none */
    /* 01c */ char zipcode [11];
    /* 027 */ char countrycode [3];
    /* 02a */ u8 pad_2a[0x2];
    /* 02c */ float longitude;
    /* 030 */ float latitude;
    /* 034 */ char place [128];
    /* 0b4 */ int birthday;
    /* 0b8 */ int birthmonth;
    /* 0bc */ int birthyear;
    /* 0c0 */ GPEnum sex;  /* GP_MALE.. */
    /* 0c4 */ GPEnum publicmask;
    /* 0c8 */ char *aimname;
    /* 0cc */ int pic;
    /* 0d0 */ int occupationid;
    /* 0d4 */ int industryid;
    /* 0d8 */ int incomeid;
    /* 0dc */ int marriedid;
    /* 0e0 */ int childcount;
    /* 0e4 */ int interests1;
    /* 0e8 */ int ownership1;
    /* 0ec */ int conntypeid;
};

struct GPIOperation {
    /* 000 */ int type;  /* GPIOperationType */
    /* 004 */ void *data;  /* GPIConnectData, GPISearchData or NULL; freed with the operation */
    /* 008 */ GPIBool blocking;
    /* 00c */ GPICallback callback;
    /* 014 */ int state;  /* GPIOperationState */
    /* 018 */ int id;  /* 1 for connect, else nextOperationID++; sent and echoed as \id\ */
    /* 01c */ GPResult result;  /* not 0: gpiProcess reports and removes the operation */
    /* 020 */ struct GPIOperation *pnext;
};

struct GPIPeerOpQueue {
    /* 000 */ GPIPeerOp *opList;
    /* 004 */ GPIPeerOp *first;
    /* 008 */ GPIPeerOp *last;
};

struct GPIPeer {
    /* 000 */ int state;  /* GPIPeerState */
    /* 004 */ GPIBool initiated;  /* we opened it */
    /* 008 */ u32 ip;
    /* 00c */ u16 port;
    /* 00e */ u8 pad_e[0x2];
    /* 010 */ GPProfile profile;  /* 10 -1 until an incoming peer has sent \auth\ */
    /* 014 */ s32 timeout;  /* time() value + 10000 */
    /* 018 */ int nackCount;  /* second \anack\ ends the attempt */
    /* 01c */ GPIBuffer inputBuffer;
    /* 02c */ GPIBuffer outputBuffer;
    /* 03c */ DArray messages;  /* GPIMessage elements */
    /* 040 */ GPIPeerOpQueue peerOpQueue;
    /* 04c */ struct GPIPeer *pnext;
};

typedef void (*GPCallback)(GPConnection *connection, void *arg, void *param);

struct GPIPeerOp {
    /* 000 */ int state;  /* 2 = finished, no timeout check */
    /* 004 */ void *userData;
    /* 008 */ GPCallback callback;
    /* 00c */ struct GPIPeerOp *next;
    /* 010 */ int type;  /* GPI_BM_KEYS_REQUEST (0x68) */
    /* 014 */ u32 timeout;  /* current_time() value */
};

struct GPIProfile {
    /* 000 */ GPProfile profileId;  /* hash key */
    /* 004 */ int userId;
    /* 008 */ GPIBuddyStatus *buddyStatus;  /* a buddy has exactly one of these two */
    /* 00c */ GPIBuddyStatusInfo *buddyStatusInfo;
    /* 010 */ GPIInfoCache *cache;
    /* 014 */ char *authSig;  /* signature of a buddy request, 32 characters */
    /* 018 */ int requestCount;  /* open buddy requests of this profile */
    /* 01c */ char *peerSig;  /* \sig\ of \pi\, used in the peer \auth\ message */
};

typedef s32 GT2Bool;

typedef void (*gt2ConnectAttemptCallback)(GT2Socket socket, GT2Connection connection, u32 ip, u16 port, s32 latency, u8 *message, s32 len);

typedef void (*gt2SocketErrorCallback)(GT2Socket socket);

typedef void (*gt2DumpCallback)(GT2Socket socket, GT2Connection connection, u32 ip, u16 port, GT2Bool reset, const u8 *message, s32 len);

typedef GT2Bool (*gt2UnrecognizedMessageCallback)(GT2Socket socket, u32 ip, u16 port, u8 *message, s32 len);

struct GTI2Socket {
    /* 000 */ SOCKET socket;
    /* 004 */ u32 ip;  /* own address from getsockname, network byte order */
    /* 008 */ u16 port;  /* own port, host byte order */
    /* 00a */ u8 pad_a[2];
    /* 00c */ void *connections;  /* HashTable of GTI2Connection *, 32 buckets */
    /* 010 */ void *closedConnections;  /* DArray of GTI2Connection *, its free function deletes the connection */
    /* 014 */ GT2Bool close;  /* close when callbackLevel is 0 again */
    /* 018 */ GT2Bool error;  /* gti2SocketError was called */
    /* 01c */ s32 callbackLevel;  /* running user callbacks */
    /* 020 */ gt2ConnectAttemptCallback connectAttemptCallback;  /* NULL = not listening */
    /* 024 */ gt2SocketErrorCallback socketErrorCallback;
    /* 028 */ gt2DumpCallback sendDumpCallback;
    /* 02c */ gt2DumpCallback receiveDumpCallback;
    /* 030 */ gt2UnrecognizedMessageCallback unrecognizedMessageCallback;
    /* 034 */ s32 unk_34;  /* not used here; user data in the public type */
    /* 038 */ s32 outgoingBufferSize;  /* size of the outgoing buffer of new connections */
    /* 03c */ s32 incomingBufferSize;
    /* 040 */ s32 protocolType;  /* GTI2ProtocolType, always 0 in this game */
    /* 044 */ s32 protocolOffset;  /* bytes in front of the magic: 0, 2 for VDP */
    /* 048 */ s32 unk_48;  /* not used here; broadcast flag in the public type */
};

struct Conn_020a7464 {
    u8 pad0[0x100];
    s32 f100;               /* 0x100 */
    u8 pad104[0x5d4 - 0x104];
    GPIPeer *ops; /* 0x5d4 */
};

struct Info_020a7464 {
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
};

#pragma thumb on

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

BOOL gpiCheckForError(Conn_020a7464 **c, char *in, s32 a);
BOOL gpiValueForKey(char *in, const char *key, char *out, s32 n);
s32 strncmp(const char *a, const char *b, u32 n);
s32 atoi(const char *s);
double atof(const char *s);
void gpiSetError(Conn_020a7464 **c, s32 code, const char *msg);
void gpiSetErrorString(Conn_020a7464 **c, const char *msg);
void gpiCallErrorCallback(Conn_020a7464 **c, s32 err, s32 fatal);
void gpiGetProfile(Conn_020a7464 **c, s32 pid, GPIProfile **out);
s32 gpiIntToDate(Conn_020a7464 **c, s32 v, s32 *day, s32 *month, s32 *year);
GPIProfile *gpiProfileListAdd(Conn_020a7464 **c, s32 pid);
void gsifree(void *p);
char *goastrdup(const char *s);
void gpiSetInfoCache(Conn_020a7464 **c, GPIProfile *p, Info_020a7464 *info);
void *gsimalloc(u32 size);
void gpiInfoCacheToArg(Info_020a7464 *info, void *out);
s32 gpiAddCallback(Conn_020a7464 **c, GPICallback cb, void *arg, GPIOperation *op, s32 type);
void gpiRemoveOperation(Conn_020a7464 **c, GPIOperation *op);

#define PARSE_ERR(msg)                          \
    do {                                        \
        gpiSetError(conn, 1, msg);            \
        gpiCallErrorCallback(conn, 3, 1);              \
        return 3;                               \
    } while (0)

#define READ_INT(key, field)                                    \
    if (!gpiValueForKey(input, key, buf, 0x40))                  \
        info.field = 0;                                         \
    else                                                        \
        info.field = atoi(buf);

#define READ_STR(key, field, n)                                 \
    if (!gpiValueForKey(input, key, info.field, n))              \
        info.field[0] = '\0';

s32 gpiProcessGetInfo(Conn_020a7464 **conn, GPIOperation *op, char *input) {
    Info_020a7464 info;
    char homepage[0x4c];
    char buf[0x40];
    char nick[0x1f];
    char uniquenick[0x15];
    char email[0x33];
    char firstname[0x1f];
    char lastname[0x1f];
    char aimname[0x33];
    GPIProfile *profile;
    GPICallback cb;
    Conn_020a7464 *o = *conn;
    s32 pid;
    BOOL found;
    GPIPeer *it;
    s32 r;

    if (gpiCheckForError(conn, input, 1))
        return 4;
    if (strncmp(input, data_0211091c, 4))
        PARSE_ERR(data_02110924);
    if (!gpiValueForKey(input, data_02110954, buf, 0x40))
        PARSE_ERR(data_02110924);
    pid = atoi(buf);
    gpiGetProfile(conn, pid, &profile);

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
    if (!gpiValueForKey(input, data_02110998, buf, 0x40))
        info.icquin = -1;
    else
        info.icquin = atoi(buf);
    READ_STR(data_021109a4, homepage, 0x4c)
    READ_STR(data_021109b0, zipcode, 0xb)
    READ_STR(data_021109bc, countrycode, 3)
    if (!gpiValueForKey(input, data_021109cc, buf, 0x40))
        info.longitude = 0;
    else
        info.longitude = (float)atof(buf);
    if (!gpiValueForKey(input, data_021109d4, buf, 0x40))
        info.latitude = 0;
    else
        info.latitude = (float)atof(buf);
    READ_STR(data_021109dc, place, 0x80)
    if (!gpiValueForKey(input, data_021109e4, buf, 0x40)) {
        info.day = 0;
        info.month = 0;
        info.year = 0;
    } else {
        r = gpiIntToDate(conn, atoi(buf), &info.day, &info.month, &info.year);
        if (r != 0)
            return r;
    }
    if (!gpiValueForKey(input, data_021109f0, buf, 0x40))
        info.sex = 0x502;
    else if (buf[0] == '0')
        info.sex = 0x500;
    else if (buf[0] == '1')
        info.sex = 0x501;
    else
        info.sex = 0x502;
    if (!gpiValueForKey(input, data_021109f8, buf, 0x40))
        info.publicmask = -1;
    else
        info.publicmask = atoi(buf);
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
    if (!gpiValueForKey(input, data_02110a50, buf, 0x40))
        PARSE_ERR(data_02110924);

    found = o->f100;
    for (it = o->ops; it != NULL; it = it->pnext) {
        if (it->profile == pid && it->state == 0x65) {
            if (profile == NULL)
                profile = gpiProfileListAdd(conn, pid);
            it->state = 0x66;
            found = TRUE;
        }
    }
    if (profile == NULL && o->f100 != 0)
        profile = gpiProfileListAdd(conn, pid);
    if (found) {
        gsifree(profile->peerSig);
        profile->peerSig = NULL;
        profile->peerSig = goastrdup(buf);
    }
    if (o->f100 != 0)
        gpiSetInfoCache(conn, profile, &info);

    cb = op->callback;
    if (cb.callback != NULL) {
        GTI2Socket *arg = (GTI2Socket *)gsimalloc(0x204);
        if (arg == NULL) {
            gpiSetErrorString(conn, data_02110a58);
            return 1;
        }
        gpiInfoCacheToArg(&info, arg);
        arg->socket = 0;
        arg->ip = pid;
        r = gpiAddCallback(conn, cb, arg, op, 0);
        if (r != 0)
            return r;
    }
    gpiRemoveOperation(conn, op);
    return 0;
}

#pragma thumb reset
