#ifndef LIBS_GAMESPY_GP_GPIINFO_H
#define LIBS_GAMESPY_GP_GPIINFO_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/gp/gpiBuddy.h"
#include "libs/GameSpy/gp/types.h"

typedef struct Conn_020a7464 Conn_020a7464;
typedef struct Dst_020a7264 Dst_020a7264;
typedef struct GPIInfoCache GPIInfoCache;
typedef struct GPIOperation GPIOperation;
typedef struct GPIPeer GPIPeer;
typedef struct GPIProfile GPIProfile;
typedef struct M M;
typedef struct Src_020a7264 Src_020a7264;
typedef struct W97Buf W97Buf;
typedef struct W97Conn_gpiSetInfoi W97Conn_gpiSetInfoi;
typedef struct W97Conn_gpiSetInfos W97Conn_gpiSetInfos;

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

struct M { s32 m[9]; };

struct Src_020a7264 {
    char *nick;         /* 0x00 */
    char *uniq;         /* 0x04 */
    char *email;        /* 0x08 */
    char *first;        /* 0x0c */
    char *last;         /* 0x10 */
    char *home;         /* 0x14 */
    s32 f18;            /* 0x18 */
    char f1c[0xb];      /* 0x1c */
    char f27[5];        /* 0x27 */
    s32 f2c;            /* 0x2c */
    s32 f30;            /* 0x30 */
    char f34[0x80];     /* 0x34 */
    s32 fb4;            /* 0xb4 */
    s32 fb8;            /* 0xb8 */
    s32 fbc;            /* 0xbc */
    s32 fc0;            /* 0xc0 */
    s32 fc4;            /* 0xc4 */
    char *fc8;          /* 0xc8 */
    s32 fcc;            /* 0xcc */
    s32 fd0;            /* 0xd0 */
    s32 fd4;            /* 0xd4 */
    s32 fd8;            /* 0xd8 */
    s32 fdc;            /* 0xdc */
    s32 fe0;            /* 0xe0 */
    s32 fe4;            /* 0xe4 */
    s32 fe8;            /* 0xe8 */
    s32 fec;            /* 0xec */
};

struct Dst_020a7264 {
    u8 pad0[8];
    char nick[0x1f];    /* 0x08 */
    char uniq[0x15];    /* 0x27 */
    char email[0x33];   /* 0x3c */
    char first[0x1f];   /* 0x6f */
    char last[0x1f];    /* 0x8e */
    char home[0x4f];    /* 0xad */
    s32 ffc;            /* 0xfc */
    char f100[0xb];     /* 0x100 */
    char f10b[5];       /* 0x10b */
    s32 f110;           /* 0x110 */
    s32 f114;           /* 0x114 */
    char f118[0x80];    /* 0x118 */
    s32 f198;           /* 0x198 */
    s32 f19c;           /* 0x19c */
    s32 f1a0;           /* 0x1a0 */
    s32 f1a4;           /* 0x1a4 */
    s32 f1a8;           /* 0x1a8 */
    char f1ac[0x34];    /* 0x1ac */
    s32 f1e0;           /* 0x1e0 */
    s32 f1e4;           /* 0x1e4 */
    s32 f1e8;           /* 0x1e8 */
    s32 f1ec;           /* 0x1ec */
    s32 f1f0;           /* 0x1f0 */
    s32 f1f4;           /* 0x1f4 */
    s32 f1f8;           /* 0x1f8 */
    s32 f1fc;           /* 0x1fc */
    s32 f200;           /* 0x200 */
};

struct Conn_020a7464 {
    u8 pad0[0x100];
    s32 f100;               /* 0x100 */
    u8 pad104[0x5d4 - 0x104];
    GPIPeer *ops; /* 0x5d4 */
};

/* connection object: *(W97Conn **)conn */
struct W97Conn_gpiSetInfoi {
    u8 pad0[0x1f0];
    s32 sock;           /* 0x1f0 */
    s32 connectState;   /* 0x1f4 */
    W97Buf sockBuf;     /* 0x1f8 */
    char *input;        /* 0x208 */
    s32 inputSize;      /* 0x20c */
    W97Buf outBuf;      /* 0x210 */
    u8 pad220[0x610 - 0x220];
    char ticket[0x20];  /* 0x610 */
    u32 kaTime;         /* 0x630 */
};

/* connection object: *(W97Conn **)conn */
struct W97Conn_gpiSetInfos {
    u8 pad0[0x1f0];
    s32 sock;           /* 0x1f0 */
    s32 connectState;   /* 0x1f4 */
    W97Buf sockBuf;     /* 0x1f8 */
    char *input;        /* 0x208 */
    s32 inputSize;      /* 0x20c */
    W97Buf outBuf;      /* 0x210 */
    u8 pad220[0x610 - 0x220];
    char ticket[0x20];  /* 0x610 */
    u32 kaTime;         /* 0x630 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_0211090c[];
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
extern char data_02110a68[];
extern char data_02110a80[];
extern char data_02110a8c[];
extern char data_02110a94[];
extern char data_02110aa8[];
extern char data_02110abc[];
extern u8 data_02110ac0[];
extern u8 data_02110ac4[];
extern u8 data_02110ac8[];
extern char data_02110acc[];
extern char data_02110adc[];
extern char data_02110aec[];
extern char data_02110af8[];
extern char data_02110b04[];
extern char data_02110b14[];
extern char data_02110b24[];
extern char data_02110b34[];
extern char data_02110b48[];
extern char data_02110b58[];
extern char data_02110b68[];
extern char data_02110b78[];
extern char data_02110b88[];
extern char data_02110ba0[];
extern char data_02110bb4[];
extern char data_02110bc8[];
extern char data_02110bd4[];
extern char data_02110bec[];

BOOL gpiIsValidDate(s32 day, s32 month, s32 year);
s32 gpiIntToDate(void *p, s32 date, s32 *day, s32 *month, s32 *year);
void gpiInfoCacheToArg(Src_020a7264 *s, Dst_020a7264 *d);
s32 gpiProcessGetInfo(Conn_020a7464 **conn, GPIOperation *op, char *input);
int gpiAddLocalInfo(u8 **p, void *buf);
s32 gpiSendLocalInfo(u8 *p0, s32 p1, s32 p2);
s32 gpiSendUserInfo(u8 *p0, s32 p1, s32 p2);
s32 gpiSetInfoi(W97Conn_gpiSetInfoi **conn, s32 key, s32 val);
s32 gpiSetInfos(W97Conn_gpiSetInfos **conn, s32 info, const char *value);
int gpiSendGetInfo(u8 **p, u32 a1, u32 a2);
int gpiGetInfo(u8 **p, u32 id, s32 mode, BOOL block, u32 cb, u32 arg);
BOOL gpiSetInfoCache(u8 **p, GPIProfile *x, GPIInfoCache *d);
void gpiFreeInfoCache(GPIProfile *x);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GP_GPIINFO_H */
