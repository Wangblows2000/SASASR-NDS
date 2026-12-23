#ifndef LIBS_GAMESPY_GSTATS_GSTATS_H
#define LIBS_GAMESPY_GSTATS_GSTATS_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/types.h"

typedef struct Buf_020ac3b4 Buf_020ac3b4;
typedef struct Conn_020ac2bc Conn_020ac2bc;
typedef struct GStatsData GStatsData;
typedef struct GStatsState GStatsState;
typedef struct Key_020ac85c Key_020ac85c;
typedef struct W36GsCtx W36GsCtx;
typedef struct serverreq_t serverreq_t;

typedef void *bucketset;

typedef void *(*BucketFunc)(bucketset set, const char *name, const void *value);

struct GStatsData {
    /* 000 */ char *enc;  /* key of xcode_buf: 021115c8 for received data, 021115d8 for the text at 020fdfd4 */
    /* 004 */ SOCKET sock;  /* 1 = not connected */
    /* 008 */ s32 unk_8;  /* 20000 (0x4e20), no user left in the ROM */
    /* 00c */ char unk_c [0x28 - 0xc];  /* "esskey", "hallenge", "inal\" with a 0 in place of the first letter; no user left */
    /* 028 */ char enc1 [0x10];  /* 021115c8: 0, "ameSpy3D" */
    /* 038 */ char enc3 [0x10];  /* 021115d8: 0, "rojectAphex" */
    /* 048 */ BucketFunc bucketFuncs[7];  /* 021115e8: BucketSet, Add, Sub, Mult, Div, Concat, Avg */
    /* 064 */ void *opFuncs[3][3];  /* 02111604: [server, team, player][int, float, string] */
};

struct GStatsState {
    /* 000 */ u8 unk_0[8];
    /* 008 */ s32 rcvLen;  /* bytes in rcvBuffer */
    /* 00c */ u8 pad_c[0x4];
    /* 010 */ u8 unk_10[4];
    /* 014 */ void *serverReqs;  /* DArray of serverreq_t, NULL if there is none */
    /* 018 */ s32 rcvMax;  /* capacity of rcvBuffer without the end byte; 0x100, then doubled */
    /* 01c */ u8 unk_1c[4];
    /* 020 */ s32 valueIndex;  /* 0 or 1, buffer of value_for_key */
    /* 024 */ u8 unk_24[4];
    /* 028 */ char *rcvBuffer;
    /* 02c */ s32 initState;  /* 5 = connection complete, PersistThink does nothing in other states */
};

struct serverreq_t {
    /* 000 */ s32 reqtype;  /* reqtype_t, selects the callback signature */
    /* 004 */ s32 localid;  /* "lid" of the message */
    /* 008 */ s32 profileid;  /* "pid" of the message; stored from the answer for auth and getpid */
    /* 00c */ s32 pdtype;  /* kind of persistent data, only passed to the callback */
    /* 010 */ s32 pdindex;  /* index of the persistent data, only passed to the callback */
    /* 014 */ void *instance;  /* user pointer */
    /* 018 */ void *callback;
};

struct W36GsCtx {
    u8 pad0[0xc];
    void *vars;
    u8 pad10[0x20 - 0x10];
    void *names;
};

struct Key_020ac85c {
    char c[0x10];
};

struct Conn_020ac2bc {
    u8 pad0[4];
    s32 sock;
    s32 cap;
};

typedef void *(*Get_020ac95c)(void *vars, const char *name, void *dflt);

typedef void *(*Get_020ac918)(void *vars, const char *name, void *dflt);

struct Buf_020ac3b4 {
    char c[0x100];
};

#ifdef __cplusplus
extern "C" {
#endif

extern const Key_020ac85c data_020fdfd4;
extern const Buf_020ac3b4 data_020fdfe4;
extern Conn_020ac2bc sXcodeKey_gstats;
extern char sGameSpy3DKey_gstats[];
extern char sProjectAphexKey_gstats[];
extern u8 data_02111668[];
extern char data_0211166c[];
extern char data_02111670[];
extern char data_02111678[];
extern char data_0211167c[];
extern char data_02111684[];
extern char data_0211168c[];
extern char data_02111694[];
extern char data_02111698[];
extern char data_0211169c[];
extern char data_021116a4[];
extern char data_021116ac[];
extern char data_021116b4[];
extern char data_021116c0[];
extern char data_021116cc[];
extern char data_021116d8[];
extern char data_021116e4[];
extern char data_021116ec[];
extern GStatsState sState_gstats;
extern char sValue_gstats[2][256];

void CloseStatsConnection(void);
s32 IsStatsConnected(void);
BOOL PersistThink(void);
void xcode_buf(char *buf, s32 len);
char *value_for_key(const char *s, const char *key);
s32 value_for_key_safe(void);
void SocketReadable(void);
char *FindFinal(char *s, s32 len);
s32 FindRequest(s32 a, s32 b, s32 c);
void ProcessPlayerAuth(const char *s);
void ProcessGetPid(const char *s);
void ProcessGetData(const char *s);
void ProcessSetData(const char *s);
void ProcessStatement(char *s, s32 len);
s32 ProcessInBuffer(char *p, s32 len);
void CallReqCallback(s32 idx, s32 a, s32 b, s32 c, s32 e);
void ClosePendingCallbacks(void);
s32 GetTeamIndex(s32 p0, s32 p1);
s32 GetPlayerIndex(s32 p0, s32 p1);
s32 ServerOpInt(W36GsCtx *m, const char *name, Get_020ac918 cb, s32 dflt, s32 idx);
double ServerOpFloat(W36GsCtx *m, const char *name, Get_020ac95c cb, double dflt, s32 idx);
s32 ServerOpString(s32 p0, s32 p1, s32 p2, s32 p3);
s32 TeamOpInt(W36GsCtx *m, const char *fmt, void *cb, s32 dflt, s32 idx);
double TeamOpFloat(W36GsCtx *m, const char *fmt, void *cb, double dflt, s32 idx);
const char *TeamOpString(W36GsCtx *m, const char *fmt, void *cb, const char *dflt, s32 idx);
s32 PlayerOpInt(W36GsCtx *m, const char *fmt, void *cb, s32 dflt, s32 idx);
double PlayerOpFloat(W36GsCtx *m, const char *fmt, void *cb, double dflt, s32 idx);
const char *PlayerOpString(W36GsCtx *m, const char *fmt, void *cb, const char *dflt, s32 idx);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GSTATS_GSTATS_H */
