#ifndef LIBS_GAMESPY_SERVERBROWSING_SB_SERVERBROWSING_H
#define LIBS_GAMESPY_SERVERBROWSING_SB_SERVERBROWSING_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/serverbrowsing/sb_queryengine.h"
#include "libs/GameSpy/serverbrowsing/sb_serverlist.h"

typedef struct SBQueryEngine SBQueryEngine;
typedef struct SBServerList SBServerList;
typedef struct UnkAddr_020b2f9c UnkAddr_020b2f9c;
typedef struct UnkStruct_020b300c UnkStruct_020b300c;
typedef struct UnkStruct_020b30ac UnkStruct_020b30ac;
typedef struct UnkStruct_020b317c UnkStruct_020b317c;
typedef struct UnkStruct_020b3240 UnkStruct_020b3240;
typedef struct UnkStruct_020b327c UnkStruct_020b327c;
typedef struct _SBServer _SBServer;
typedef struct _ServerBrowser _ServerBrowser;

typedef enum SBCallbackReason {
    sbc_serveradded = 0,
    sbc_serverupdated = 1,
    sbc_serverupdatefailed = 2,
    sbc_serverdeleted = 3,
    sbc_updatecomplete = 4,
    sbc_queryerror = 5,
    sbc_serverchallengereceived = 6
} SBCallbackReason;

struct _ServerBrowser {
    /* 000 */ SBQueryEngine engine;
    /* 04c */ SBServerList list;
    /* 828 */ SBBool disconnectFlag;  /* disconnect the list when it is complete */
    /* 82c */ SBBool dontUpdate;  /* no automatic queries for added servers; only cleared here */
    /* 830 */ u32 triggerIP;  /* cleared by both callbacks after an event of this server (waits for one server) */
    /* 834 */ u16 triggerPort;
    /* 836 */ u16 pad_836;
    /* 838 */ void (*BrowserCallback)(struct _ServerBrowser *sb, SBCallbackReason reason, SBServer server, void *instance);
    /* 83c */ void *instance;
};

struct UnkAddr_020b2f9c {
    u32 addr;
    u16 port;
};

struct UnkStruct_020b30ac {
    u8 pad[0x10];
    s32 f10;
    u8 pad14[0x2c];
    u32 f40;
    u32 pad44[2];
    s32 f4c;
    u8 pad50[0x7d8];
    u32 f828;
};

struct UnkStruct_020b300c {
    u8 pad[0x4c];
    u8 f4c[0x7e0];
    u32 f82c;
    u32 pad830[2];
    u32 f838;
    u32 f83c;
};

struct UnkStruct_020b317c {
    u8 pad[0x4c];
    u8 f4c[4];
};

struct UnkStruct_020b327c {
    u8 pad[0x4c];
    u8 f4c[4];
};

struct UnkStruct_020b3240 {
    u8 pad[0x10];
    s32 f10;
    u8 pad14[0x38];
    s32 f4c;
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_0211368c[];

void ListCallback(SBServerList *c, s32 ev, _SBServer *req, _ServerBrowser *ctx);
void EngineCallback(void *unused, u32 ev, UnkAddr_020b2f9c *a, _ServerBrowser *c);
UnkStruct_020b300c *ServerBrowserNew(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, s32 flag, u32 g, u32 h);
void ServerBrowserFree(s32 p0);
s32 ServerBrowserBeginUpdate2(UnkStruct_020b30ac *m, BOOL async, u32 b, const u8 *keys, s32 nkeys, u32 x, u32 y, u32 z);
s32 ServerBrowserLimitUpdate(void *m, BOOL async, u32 b, const u8 *keys, s32 nkeys, u32 x, u32 z);
s32 ServerBrowserSendMessageToServer(UnkStruct_020b317c *m, const char *host, u16 port, u32 d, u32 e);
void ServerBrowserSendNatNegotiateCookieToServer(s32 p0, s32 p1, s32 p2, s32 p3);
void ServerBrowserRemoveServer(s32 p0);
void ServerBrowserThink(s32 p0);
void ServerBrowserHalt(s32 p0);
void ServerBrowserClear(s32 p0);
s32 ServerBrowserState(UnkStruct_020b3240 *m);
void ServerBrowserGetServer(s32 p0);
void ServerBrowserCount(s32 p0);
s32 ServerBrowserSort(UnkStruct_020b327c *m, u32 a, const char *s, u32 d);
s32 ServerBrowserGetMyPublicIPAddr(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_SERVERBROWSING_SB_SERVERBROWSING_H */
