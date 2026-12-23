#ifndef LIBS_GAMESPY_GP_GPICONNECT_H
#define LIBS_GAMESPY_GP_GPICONNECT_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/gp/gpiBuffer.h"

typedef struct Conn_020a60c4 Conn_020a60c4;
typedef struct Conn_020a649c Conn_020a649c;
typedef struct Conn_020a67e4 Conn_020a67e4;
typedef struct Conn_020a69c4 Conn_020a69c4;
typedef struct GPIBuffer GPIBuffer;
typedef struct GPIConnectData GPIConnectData;
typedef struct GPIOperation GPIOperation;
typedef struct GPIProfile GPIProfile;
typedef struct Login_020a649c Login_020a649c;
typedef struct Req_020a67e4 Req_020a67e4;

typedef enum GPIConnectState {
    GPI_NOT_CONNECTED = 0,
    GPI_CONNECT_STARTED = 1,
    GPI_NEGOTIATING = 2,
    GPI_CONNECTED = 3,
    GPI_DISCONNECTED = 4,
    GPI_PROFILE_DELETING = 5
} GPIConnectState;

typedef s32 GPIBool;

struct GPIConnectData {
    /* 000 */ char serverChallenge [128];  /* from \lc\1 */
    /* 080 */ char userChallenge [33];  /* 32 random characters */
    /* 0a1 */ char passwordHash [33];  /* MD5 hex of password or partner challenge */
    /* 0c2 */ char authtoken [256];
    /* 1c2 */ char partnerchallenge [256];
    /* 2c2 */ char cdkey [65];
    /* 303 */ u8 pad_303[0x1];
    /* 304 */ GPIBool newuser;  /* send \newuser\ before the login */
};

struct Conn_020a69c4 {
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
};

struct Conn_020a649c {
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
    GPIBuffer out;         /* 0x210 */
    u8 pad220[0x230 - 0x220];
    u16 port;           /* 0x230 */
    u8 pad232[0x608 - 0x232];
    s32 f608;           /* 0x608 */
    s32 f60c;           /* 0x60c */
    u8 pad610[0x62c - 0x610];
    s32 f62c;           /* 0x62c */
};

struct Login_020a649c {
    char f0[0x80];      /* 0x00 */
    char f80[0x21];     /* 0x80 */
    char fa1[0x21];     /* 0xa1 */
    char fc2[0x100];    /* 0xc2 */
    char f1c2[0x20];    /* 0x1c2 */
};

struct Conn_020a67e4 {
    u8 pad0[0x110];
    char nick[0x1f];    /* 0x110 */
    char uniq[0x15];    /* 0x12f */
    char email[0x33];   /* 0x144 */
    char pass[0x2d];    /* 0x177 */
    u8 pad1a4[0x1a4 - 0x1a4];
    s32 f1a4;           /* 0x1a4 */
    u8 pad1a8[0x210 - 0x1a8];
    GPIBuffer out;         /* 0x210 */
    u8 pad220[0x608 - 0x220];
    s32 f608;           /* 0x608 */
    s32 f60c;           /* 0x60c */
};

struct Req_020a67e4 {
    u8 pad0[0x2c2];
    char f2c2[0x40];    /* 0x2c2 */
};

struct Conn_020a60c4 {
    u8 pad0[0x10c];
    s32 f10c;           /* 0x10c */
    u8 pad110[0x1f0 - 0x110];
    s32 sock;           /* 0x1f0 */
    s32 state;          /* 0x1f4 */
    u8 pad1f8[0x220 - 0x1f8];
    char name[0x10];    /* 0x220 */
    u16 port;           /* 0x230 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern char GPConnectionManagerHostname[];
extern s8 data_02110488[];
extern char data_021104c8[];
extern char data_021104d4[];
extern char data_021104ec[];
extern char data_02110510[];
extern char data_02110544[];
extern char data_0211056c[];
extern char data_021105a4[];
extern char data_021105d0[];
extern char data_021105f8[];
extern char data_0211062c[];
extern char data_02110660[];
extern char data_02110688[];
extern char data_0211069c[];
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
extern char data_021107a0[];
extern char data_021107b0[];
extern char data_021107c0[];
extern char data_021107c8[];
extern char data_021107d0[];
extern char data_021107d8[];
extern char data_021107e4[];
extern char data_021107ec[];
extern char data_021107f4[];
extern char data_02110804[];
extern char data_02110810[];
extern char data_02110818[];
extern char data_02110820[];
extern char data_02110850[];
extern char data_02110858[];
extern char data_02110888[];
extern char data_02110890[];
extern char data_0211089c[];
extern char data_021108a4[];
extern char data_021108ac[];
extern char data_021108cc[];
extern char data_021108f4[];
extern char data_02110908[];

void randomString(char *buf, s32 n);
s32 gpiStartConnect(Conn_020a60c4 **conn, GPIOperation *op);
int gpiConnect(u8 **p, const char *s1, const char *s2, const char *s3, const char *s4, const char *s5, const char *s6, const char *s7, s32 a8, s32 a9, s32 a10, s32 a11, s32 a12);
s32 gpiSendLogin(Conn_020a649c **conn, Login_020a649c *l);
s32 gpiSendNewuser(Conn_020a67e4 **conn, Req_020a67e4 *r);
s32 gpiProcessConnect(Conn_020a69c4 **conn, GPIOperation *op, char *input);
int gpiCheckConnect(u8 **p);
BOOL gpiDisconnectCleanupProfile(u8 **p, GPIProfile *it);
void gpiDisconnect(u8 **p, BOOL quit);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GP_GPICONNECT_H */
