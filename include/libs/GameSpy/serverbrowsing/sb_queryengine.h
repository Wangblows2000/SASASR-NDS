#ifndef LIBS_GAMESPY_SERVERBROWSING_SB_QUERYENGINE_H
#define LIBS_GAMESPY_SERVERBROWSING_SB_QUERYENGINE_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/aoss/aoss.h"
#include "libs/GameSpy/common/hashtable.h"
#include "libs/GameSpy/serverbrowsing/sb_serverlist.h"
#include "libs/GameSpy/types.h"

typedef struct SBQueryEngine SBQueryEngine;
typedef struct SBServerFIFO SBServerFIFO;
typedef struct SOCSockAddrIn SOCSockAddrIn;
typedef struct UnkCtx_020b21c4 UnkCtx_020b21c4;
typedef struct UnkCtx_020b2458 UnkCtx_020b2458;
typedef struct UnkList_020b217c UnkList_020b217c;
typedef struct UnkMgr_020b26e8 UnkMgr_020b26e8;
typedef struct UnkMsg13_020b21c4 UnkMsg13_020b21c4;
typedef struct UnkPkt_020b21c4 UnkPkt_020b21c4;
typedef struct UnkPkt_020b26e8 UnkPkt_020b26e8;
typedef struct UnkStruct_020b25f0 UnkStruct_020b25f0;
typedef struct _SBServer _SBServer;

#define MAX_QUERY_KEYS    20

typedef enum SBQueryEngineCallbackReason {
    qe_updatesuccess = 0,
    qe_updatefailed = 1,
    qe_engineidle = 2,
    qe_challengereceived = 3
} SBQueryEngineCallbackReason;

struct SBServerFIFO {
    /* 000 */ u8 pad_0[0x8];
    /* 008 */ s32 count;
};

struct SBQueryEngine {
    /* 000 */ s32 queryversion;  /* QVERSION_ */
    /* 004 */ s32 maxupdates;  /* queries at the same time */
    /* 008 */ SBServerFIFO querylist;  /* running */
    /* 014 */ SBServerFIFO pendinglist;  /* waiting */
    /* 020 */ SOCKET querysock;
    /* 024 */ s32 unk_24;  /* no access; icmpsock in the SDK */
    /* 028 */ u32 mypublicip;
    /* 02c */ u8 serverkeys[MAX_QUERY_KEYS];  /* key ids of the basic query */
    /* 040 */ s32 numserverkeys;
    /* 044 */ void (*ListCallback)(struct SBQueryEngine *engine, SBQueryEngineCallbackReason reason, SBServer server, void *instance);
    /* 048 */ void *instance;
};

struct _SBServer {
    /* 000 */ u32 publicip;  /* network order */
    /* 004 */ u16 publicport;  /* network order */
    /* 006 */ u16 pad_6;
    /* 008 */ u32 privateip;  /* used when the public address is our own */
    /* 00c */ u16 privateport;
    /* 00e */ u16 pad_e;
    /* 010 */ u32 icmpip;
    /* 014 */ u8 state;  /* STATE_ */
    /* 015 */ u8 flags;
    /* 016 */ u16 pad_16;
    /* 018 */ HashTable keyvals;
    /* 01c */ u32 updatetime;  /* send time while a query runs (also echoed as request key), then the ping */
    /* 020 */ u32 querychallenge;
    /* 024 */ struct _SBServer *next;
    /* 028 */ u8 splitResponseBitmap;  /* 0xff = all split packets received */
    /* 029 */ u8 pad_29[3];
};

struct UnkList_020b217c {
    _SBServer *head;
    _SBServer *tail;
    s32 count;
};

typedef void (*UnkCb_020b2458)(UnkCtx_020b2458 *c, int ev, _SBServer *k, void *arg);

struct UnkCtx_020b2458 {
    u8 pad0[8];
    u8 list[0x2c - 8];
    u8 ids[0x40 - 0x2c];
    s32 count;
    UnkCb_020b2458 cb;
    void *cbArg;
};

struct UnkStruct_020b25f0 {
    s32 f0;
    u8 pad4[4];
    _SBServer *f8;
    u8 padc[0x14];
    s32 f20;
    u8 pad24[4];
    u32 f28;
};

struct UnkPkt_020b21c4 {
    u32 addr;
    u16 port;
    u16 pad6;
    u32 addr2;
    u16 port2;
    u16 pade;
    u8 pad10[4];
    u8 flags;
    u8 flags2;
    u8 pad16[6];
    u32 time;
    u32 id;
};

struct UnkCtx_020b21c4 {
    s32 state;
    u8 pad4[4];
    u8 list[0x18];
    s32 sock;
    u8 pad24[4];
    u32 addr;
    u8 name[0x14];
    s32 namelen;
};

struct UnkMsg13_020b21c4 { u8 b[13]; };

struct UnkPkt_020b26e8 {
    u8 pad[0x15];
    u8 flags;
    u8 pad16[6];
    u32 time;
};

struct UnkMgr_020b26e8 {
    u8 pad[8];
    UnkPkt_020b26e8 *head;
    u8 padc[0x38];
    void (*cb)(struct UnkMgr_020b26e8 *m, s32 ev, UnkPkt_020b26e8 *p, void *arg);
    void *arg;
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkMsg13_020b21c4 data_02113598;
extern SOCSockAddrIn data_021135a8;
extern char data_021135b4[];
extern u8 data_021135c0[];

void FIFOAddRear(u8 *p0, u8 *p1);
void FIFOAddFront(u8 *p0, u8 *p1);
s32 FIFOGetFirst(u8 *p0);
BOOL FIFORemove(UnkList_020b217c *list, _SBServer *item);
void FIFOClear(u8 *p0);
void QEStartQuery(UnkCtx_020b21c4 *c, UnkPkt_020b21c4 *p);
void SBQueryEngineInit(SBQueryEngine *c, u32 a, u32 b, s32 flag, u32 e, u32 f);
void SBQueryEngineSetPublicIP(u8 *p0, s32 p1);
void SBEngineHaltUpdates(s32 p0);
void SBEngineCleanup(u8 *p0);
void SBQueryEngineUpdateServer(SBQueryEngine *m, _SBServer *p, BOOL front, u32 kind, BOOL flag);
void ParseSingleQR2Reply(UnkCtx_020b2458 *c, _SBServer *k, const s8 *buf, s32 len);
void ParseSingleGOAReply(u8 *p0, u8 *p1, s32 p2);
s32 ParseSingleICMPReply(void);
void ProcessIncomingReplies(UnkStruct_020b25f0 *c, BOOL listen);
void TimeoutOldQueries(UnkMgr_020b26e8 *m);
void QueueNextQueries(SBQueryEngine *m);
void SBQueryEngineThink(SBQueryEngine *m);
void SBQueryEngineAddQueryKey(u8 *p0, s32 p1);
void SBQueryEngineRemoveServerFromFIFOs(s32 p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_SERVERBROWSING_SB_QUERYENGINE_H */
