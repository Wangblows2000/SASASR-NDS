#ifndef LIBS_GAMESPY_GP_GP_H
#define LIBS_GAMESPY_GP_GP_H

#include <nitro/types.h>
#include "base.h"

typedef struct GPBuddyStatus GPBuddyStatus;
typedef struct Res_020a3070 Res_020a3070;
typedef struct Res_020a313c Res_020a313c;
typedef struct Res_020a31b0 Res_020a31b0;
typedef struct Res_020a38b0 Res_020a38b0;
typedef struct UnkStruct_020a368c UnkStruct_020a368c;

struct GPBuddyStatus {
    /* 000 */ s32 profile;
    /* 004 */ s32 status;  /* 6 = the friend plays in a server-client group */
    /* 008 */ char statusString [0x100];  /* "/SCM/n/SCN/n/VER/n/LCK/n" */
    /* 108 */ char locationString [0x100];  /* base64 of the user's own status data */
    /* 208 */ u32 ip;
    /* 20c */ s32 port;
    /* 210 */ s32 unk_210;
};

struct Res_020a3070 { u32 w[8]; };

typedef void (*Cb_020a3070)(void *p, Res_020a3070 *r, void *ud);

struct Res_020a31b0 { u32 w[0x81]; };

typedef void (*Cb_020a31b0)(void *p, Res_020a31b0 *r, void *ud);

struct Res_020a38b0 { u32 a; u32 b; u32 c; };

typedef void (*Cb_020a38b0)(void *p, Res_020a38b0 *r, void *ud);

struct Res_020a313c { u32 a; u32 b; u32 c; u32 d; };

typedef void (*Cb_020a313c)(void *p, Res_020a313c *r, void *ud);

struct UnkStruct_020a368c {
    u8 pad0[0x108];
    s32 busy;           /* 0x108 */
    u8 pad10C[0x198 - 0x10c];
    s32 unk198;         /* 0x198 */
    u8 pad19C[0x1f4 - 0x19c];
    s32 state;          /* 0x1f4 */
    u8 pad1F8[0x210 - 0x1f8];
    u8 out[0x2c];       /* 0x210 */
    u32 id;             /* 0x23c */
    u8 pad240[0x3b8 - 0x240];
    char name[0x100];   /* 0x3b8 */
    char pass[0x100];   /* 0x4b8 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_0210ff38[];
extern char data_0210ff48[];
extern char data_0210ff58[];
extern char data_0210ff5c[];
extern char data_0210ff8c[];
extern char data_0210ff9c[];
extern const char data_0210ffa8[];
extern char data_0210ffb4[];
extern char data_0210ffc4[];
extern const char data_0210ffd0[];
extern char data_0210ffd8[];
extern char data_0210ffe8[];
extern const char data_0210fff8[];
extern const char data_02110010[];
extern const char data_02110028[];
extern const char data_02110034[];
extern const char data_02110044[];
extern char data_02110050[];

int gpInitialize(void *p, int a1, int a2, int a3);
void gpDestroy(u8 *p0);
int gpProcess(u8 **p);
int gpSetCallback(u8 **p, u32 idx, u32 a, u32 b);
int gpConnectPreAuthenticatedA(u8 **p, const char *s1, const char *s2, int a3, int a4, Cb_020a3070 cb, void *ud);
void gpDisconnect(u8 *p0);
int gpProfileSearchA(u8 **p, int a1, int a2, int a3, int a4, int a5, int a6, int a7, Cb_020a313c cb, void *ud);
int gpGetInfo(u8 **p, int a1, int a2, int a3, Cb_020a31b0 cb, void *ud);
int gpSetInfosA(u8 **p, int a1, int a2);
int gpSendBuddyRequestA(u8 **p, u32 a1, const char *path);
int gpAuthBuddyRequest(u8 **p, int a1);
int gpDenyBuddyRequest(u8 **p, int a1);
int gpGetNumBuddies(u8 **p, u32 *out);
int gpGetBuddyStatus(u8 **p, s32 idx, GPBuddyStatus *out);
int gpGetBuddyIndex(u8 **p, int a1, s32 *out);
BOOL gpIsBuddy(u8 **p, int a1);
int gpDeleteBuddy(u8 **p, int a1);
s32 gpSetStatusA(UnkStruct_020a368c **conn, u32 id, const char *name, const char *pass);
int gpSendBuddyMessageA(u8 **p, int a1, int a2);
int gpGetReverseBuddiesList(u8 **p, int a1, int a2, int a3, Cb_020a38b0 cb, void *ud);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GP_GP_H */
