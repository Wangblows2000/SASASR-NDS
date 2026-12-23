#include <nitro/types.h>
#include "libs/DWC/main/dwc_main.h"
#include "libs/DWC/base/dwc_connectinet.h"
#include "libs/DWC/base/dwc_error.h"
#include "libs/DWC/base/dwc_init.h"
#include "libs/DWC/base/dwc_memfunc.h"
#include "libs/DWC/common/dwc_common.h"
#include "libs/DWC/friend/dwc_friend.h"
#include "libs/DWC/login/dwc_login.h"
#include "libs/DWC/match/dwc_match.h"
#include "libs/DWC/transport/dwc_transport.h"
#include "libs/GameSpy/common/gsAvailable.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/gp/gp.h"
#include "libs/GameSpy/gstats/gstats.h"
#include "libs/GameSpy/gt2/gt2Main.h"
#include "libs/GameSpy/gt2/gt2Utility.h"
#include "libs/GameSpy/qr2/qr2.h"
#include "libs/GameSpy/serverbrowsing/sb_serverbrowsing.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"
#include "libs/NitroSDK/mi/mi_memory.h"

typedef struct UnkCtx93_02120454 UnkCtx93_02120454;
typedef struct UnkCtx_02120454 UnkCtx_02120454;
typedef struct UnkEnt93_020ad778 UnkEnt93_020ad778;
typedef struct UnkStruct93_02120454_DWC_ProcessFriendsMatch UnkStruct93_02120454_DWC_ProcessFriendsMatch;
typedef struct UnkStruct93_02120454_DWCi_ProcessConnectionClosed UnkStruct93_02120454_DWCi_ProcessConnectionClosed;
typedef struct UnkStruct_02091a04 UnkStruct_02091a04;
typedef struct UnkStruct_02120454_DWC_CloseAllConnectionsHard UnkStruct_02120454_DWC_CloseAllConnectionsHard;
typedef struct UnkStruct_02120454_DWC_ConnectToAnybodyAsync UnkStruct_02120454_DWC_ConnectToAnybodyAsync;
typedef struct UnkStruct_02120454_DWC_ConnectToFriendsAsync UnkStruct_02120454_DWC_ConnectToFriendsAsync;
typedef struct UnkStruct_02120454_DWC_ConnectToGameServerAsync UnkStruct_02120454_DWC_ConnectToGameServerAsync;
typedef struct UnkStruct_02120454_DWC_GetAIDBitmap UnkStruct_02120454_DWC_GetAIDBitmap;
typedef struct UnkStruct_02120454_DWC_GetAIDList UnkStruct_02120454_DWC_GetAIDList;
typedef struct UnkStruct_02120454_DWC_GetMyAID UnkStruct_02120454_DWC_GetMyAID;
typedef struct UnkStruct_02120454_DWC_GetNumConnectionHost UnkStruct_02120454_DWC_GetNumConnectionHost;
typedef struct UnkStruct_02120454_DWC_GetServerAID UnkStruct_02120454_DWC_GetServerAID;
typedef struct UnkStruct_02120454_DWC_InitFriendsMatch UnkStruct_02120454_DWC_InitFriendsMatch;
typedef struct UnkStruct_02120454_DWC_LoginAsync UnkStruct_02120454_DWC_LoginAsync;
typedef struct UnkStruct_02120454_DWC_SetupGameServer UnkStruct_02120454_DWC_SetupGameServer;
typedef struct UnkStruct_02120454_DWC_ShutdownFriendsMatch UnkStruct_02120454_DWC_ShutdownFriendsMatch;
typedef struct UnkStruct_02120454_DWC_UpdateServersAsync UnkStruct_02120454_DWC_UpdateServersAsync;
typedef struct UnkStruct_02120454_DWCi_GPRecvBuddyMessageCallback UnkStruct_02120454_DWCi_GPRecvBuddyMessageCallback;
typedef struct UnkStruct_02120454_DWCi_GT2Startup UnkStruct_02120454_DWCi_GT2Startup;
typedef struct UnkStruct_02120454_DWCi_GetGT2ConnectionByAid UnkStruct_02120454_DWCi_GetGT2ConnectionByAid;
typedef struct UnkWork_02090e44 UnkWork_02090e44;
typedef struct UnkWork_020913b4 UnkWork_020913b4;
typedef struct W32Ctx W32Ctx;
typedef struct W32Root_DWCi_CloseConnectionHardByAid W32Root_DWCi_CloseConnectionHardByAid;
typedef struct W32Root_DWCi_HandleGPError_dwc_main W32Root_DWCi_HandleGPError_dwc_main;
typedef struct W32Root_DWCi_IsNodeListValid W32Root_DWCi_IsNodeListValid;
typedef struct W32Root_DWCi_MatchedCallback W32Root_DWCi_MatchedCallback;

struct UnkCtx_02120454 {
    u32 unk0;
    u8 pad4[0x10];
    u32 unk14;
    u32 unk18;
    u8 pad1C[0x8];
    s32 state;        /* 0x24 */
    u8 pad28[0x8];
    u16 name[0x1a];   /* 0x30 */
    u32 unk64;        /* 0x64 */
    u32 unk68;        /* 0x68 */
    u8 pad6C[0x4];
    u32 unk70;
    u32 unk74;
    u32 unk78;
    u32 unk7C;
    u32 unk80;
    u32 unk84;
    u8 pad88[0x50];
    u8 unkD8[0x100];  /* 0xd8 */
    u8 unk1D8[0x4];   /* 0x1d8 */
};

struct UnkStruct_02120454_DWC_CloseAllConnectionsHard {
    u32 unk0;
    UnkCtx_02120454 *p; /* 0x04 */
};

struct UnkStruct_02120454_DWC_ConnectToAnybodyAsync {
    u32 unk0;
    UnkCtx_02120454 *p; /* 0x04 */
};

struct UnkWork_020913b4 {
    u8 pad[0x24];
    s32 f24;
    u8 pad28[0x80 - 0x28];
    u32 f80;
    u32 f84;
};

struct UnkStruct_02120454_DWC_ConnectToFriendsAsync {
    u32 f0;
    UnkWork_020913b4 *w;
};

struct UnkStruct_02120454_DWC_ConnectToGameServerAsync {
    u32 unk0;
    UnkCtx_02120454 *p; /* 0x04 */
};

struct UnkStruct_02120454_DWC_GetAIDBitmap {
    u32 unk0;
    UnkCtx_02120454 *p; /* 0x04 */
};

struct UnkStruct_02120454_DWC_GetAIDList {
    u32 unk0;
    UnkCtx_02120454 *p; /* 0x04 */
};

struct UnkStruct_02120454_DWC_GetMyAID {
    u32 unk0;
    UnkCtx_02120454 *p; /* 0x04 */
};

struct UnkStruct_02120454_DWC_GetNumConnectionHost {
    u32 unk0;
    UnkCtx_02120454 *p; /* 0x04 */
};

struct UnkStruct_02120454_DWC_GetServerAID {
    u32 unk0;
    UnkCtx_02120454 *p; /* 0x04 */
};

struct UnkWork_02090e44 {
    u32 f0;
    void *f4;
    void *f8;
    void *fc;
    void *f10;
    u32 f14;
    u32 f18;
    u32 f1c;
    void *f20;
    u32 f24;
    u32 f28;
    u8 pad2c;
    u8 f2d;
    u8 pad2e[2];
    u8 f30[0x34];
    u32 f64;
    char *f68;
    char *f6c;
    u32 f70;
    u32 f74;
    u32 f78;
    u32 f7c;
    u32 f80;
    u32 f84;
    u32 f88;
    u32 f8c;
    u8 f90[0x2f0 - 0x90];
    u8 f2f0[0x350 - 0x2f0];
    u8 f350[0xb28 - 0x350];
    u8 fb28[0x1250 - 0xb28];
};

struct UnkStruct_02120454_DWC_InitFriendsMatch {
    UnkWork_02090e44 *dummy;
    UnkWork_02090e44 *w;
};

struct UnkStruct_02120454_DWC_LoginAsync {
    u32 unk0;
    DWCMain *p; /* 0x04 */
};

typedef void (*UnkCb93_02120454)(s32 err, BOOL a, BOOL b, u8 id, s32 c, u32 arg);

struct UnkCtx93_02120454 {
    u32 unk0;           /* 0x000 */
    u8 pad4[0x18];
    u8 unk1C[8];        /* 0x01c */
    s32 state;          /* 0x024 */
    u8 pad28[5];
    u8 unk2D;           /* 0x02d */
    u8 pad2E[0x5a];
    UnkCb93_02120454 cb; /* 0x088 */
    u32 cbArg;          /* 0x08c */
    u8 pad90[8];
    u32 unk98;          /* 0x098 */
    u8 pad9C[0x360 - 0x9c];
    void *unk360;       /* 0x360 */
    u8 unk364;          /* 0x364 */
    u8 unk365;          /* 0x365 */
    u8 unk366;          /* 0x366 */
    u8 pad367[5];
    u32 unk36C;         /* 0x36c */
    u8 pad370[0x24];
    u32 unk394;         /* 0x394 */
    u32 unk398;         /* 0x398 */
    u8 unk39C;          /* 0x39c */
    u8 pad39D[0x96c - 0x39d];
    u32 unk96C;         /* 0x96c */
    u8 pad970[0x9c8 - 0x970];
    u32 unk9C8;         /* 0x9c8 */
    u8 pad9CC[0xa28 - 0x9cc];
    u8 unkA28;          /* 0xa28 */
    u8 padA29[0xab8 - 0xa29];
    u64 unkAB8;         /* 0xab8 */
    u8 padAC0[0xadc - 0xac0];
    u32 unkADC;         /* 0xadc */
    u8 padAE0[0x10];
    u64 unkAF0;         /* 0xaf0 */
    u8 padAF8[0xb14 - 0xaf8];
    u32 unkB14;         /* 0xb14 */
};

struct UnkStruct93_02120454_DWC_ProcessFriendsMatch {
    u32 unk0;
    UnkCtx93_02120454 *p; /* 0x04 */
};

struct UnkStruct_02120454_DWC_SetupGameServer {
    u32 unk0;
    UnkCtx_02120454 *p; /* 0x04 */
};

struct UnkStruct_02120454_DWC_ShutdownFriendsMatch {
    u32 f0;
    DWCMain *w;
};

struct UnkStruct_02120454_DWC_UpdateServersAsync {
    u32 unk0;
    UnkCtx_02120454 *p; /* 0x04 */
};

typedef void (*W32Cb)(s32, s32, s32, s32, s32, u32);

struct W32Ctx {
    u8 pad0[0x24];
    s32 state;      /* 0x24 */
    s32 prevState;  /* 0x28 */
    u8 pad2C[0x54];
    W32Cb cb;       /* 0x80 */
    u32 cbArg;      /* 0x84 */
    u8 pad88[0xc];
    s32 unk94;      /* 0x94 */
    u8 pad98[0x96c - 0x98];
    s32 unk96C;     /* 0x96c */
    u8 pad970[0xb05 - 0x970];
    u8 unkB05;      /* 0xb05 */
};

struct W32Root_DWCi_CloseConnectionHardByAid {
    u32 unk0;
    W32Ctx *p; /* 0x04 */
};

struct UnkStruct_02120454_DWCi_GPRecvBuddyMessageCallback {
    u32 unk0;
    UnkCtx_02120454 *p; /* 0x04 */
};

struct UnkStruct_02120454_DWCi_GT2Startup {
    u32 unk0;
    UnkCtx_02120454 *p; /* 0x04 */
};

struct UnkStruct_02091a04 {
    u8 f0;
    u8 f1;
    u8 pad[2];
    s32 f4;
};

struct UnkStruct_02120454_DWCi_GetGT2ConnectionByAid {
    u32 f0;
    u32 f4;
};

struct W32Root_DWCi_HandleGPError_dwc_main {
    u32 unk0;
    W32Ctx *p; /* 0x04 */
};

struct W32Root_DWCi_IsNodeListValid {
    u32 unk0;
    W32Ctx *p; /* 0x04 */
};

struct W32Root_DWCi_MatchedCallback {
    u32 unk0;
    DWCMain *p; /* 0x04 */
};

struct UnkStruct93_02120454_DWCi_ProcessConnectionClosed {
    u32 unk0;
    DWCMain *p; /* 0x04 */
};

struct UnkEnt93_020ad778 {
    u8 b0;
    u8 b1;
    u8 pad2[2];
    u32 unk4;
};

#pragma thumb on

void DWC_InitFriendsMatch(UnkObj_02090e44 *obj, u32 a1, char *name, u32 sz1, u32 sz2, u32 a5, u32 a6) {
    u32 n;

    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w = ((void * (*)(u32, u32))DWC_Alloc)(4, 0x1250);
    MI_CpuFill8((*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w, 0, 0x1250);
    DWC_ClearError();
    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f0 = 0;
    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f4 = DWCi_GT2ConnectedCallback;
    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f8 = DWCi_GT2ReceivedCallback_dwc_main;
    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->fc = DWCi_GT2ClosedCallback;
    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f10 = DWCi_GT2PingCallback_dwc_main;
    if (sz1 == 0) {
        sz1 = 4;
        sz1 <<= 11;
    }
    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f14 = sz1;
    if (sz2 == 0) {
        sz2 = 0x2000;
    }
    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f18 = sz2;
    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f1c = 0;
    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f20 = obj;
    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f24 = 0;
    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f28 = 0;
    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f2d = 0;
    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f64 = 0;
    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f68 = gcd_gamename;
    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f6c = gcd_secret_key;
    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f70 = 0;
    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f74 = 0;
    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f78 = 0;
    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f7c = 0;
    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f80 = 0;
    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f84 = 0;
    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f88 = 0;
    (*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f8c = 0;
    DWCi_InitConnectionList();
    DWCi_LoginInit((UnkCtx_02120450 *)(*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f90, (u32)obj, &(*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f1c, a1, obj->f24, (u32)(*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f30, (u32)DWCi_LoginCallback, 0);
    DWCi_FriendInit((UnkCtx_0212043c *)(*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f2f0, (u32)&(*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f1c, (u32)(*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f30, (u8 *)a5, a6);
    DWCi_MatchInit((u32)(*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f350, (u32)&(*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f1c, (u32)(*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w, (u32)&(*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->f4, (u32)gcd_gamename, (u32)gcd_secret_key, a5, a6);
    DWCi_InitTransport((s32)(*(UnkStruct_02120454_DWC_InitFriendsMatch *)sWork_dwc_main).w->fb28);
    if (strlen(name) < 0x100) {
        n = strlen(name);
    } else {
        n = 0xff;
    }
    MI_CpuCopy8(name, gcd_secret_key, n);
    gcd_secret_key[n] = 0;
}

void DWC_ShutdownFriendsMatch(void) {
    if ((*(UnkStruct_02120454_DWC_ShutdownFriendsMatch *)sWork_dwc_main).w == 0) {
        return;
    }
    if ((*(UnkStruct_02120454_DWC_ShutdownFriendsMatch *)sWork_dwc_main).w->matchControl.qr2) {
        qr2_shutdown((s32)(*(UnkStruct_02120454_DWC_ShutdownFriendsMatch *)sWork_dwc_main).w->matchControl.qr2);
        (*(UnkStruct_02120454_DWC_ShutdownFriendsMatch *)sWork_dwc_main).w->matchControl.qr2 = 0;
    }
    (*(UnkStruct_02120454_DWC_ShutdownFriendsMatch *)sWork_dwc_main).w->matchControl.isQR2ShutdownRequested = 0;
    if ((*(UnkStruct_02120454_DWC_ShutdownFriendsMatch *)sWork_dwc_main).w->matchControl.serverBrowser) {
        ServerBrowserFree((s32)(*(UnkStruct_02120454_DWC_ShutdownFriendsMatch *)sWork_dwc_main).w->matchControl.serverBrowser);
        (*(UnkStruct_02120454_DWC_ShutdownFriendsMatch *)sWork_dwc_main).w->matchControl.serverBrowser = 0;
    }
    DWCi_FreeNatNegotiation();
    DWCi_SetStatsClosing();
    CloseStatsConnection();
    DWCi_ClearStatsClosing();
    if ((*(UnkStruct_02120454_DWC_ShutdownFriendsMatch *)sWork_dwc_main).w->gpConnection) {
        gpSetCallback((u8 **)&(*(UnkStruct_02120454_DWC_ShutdownFriendsMatch *)sWork_dwc_main).w->gpConnection, 0, 0, 0);
        gpSetCallback((u8 **)&(*(UnkStruct_02120454_DWC_ShutdownFriendsMatch *)sWork_dwc_main).w->gpConnection, 3, 0, 0);
        gpSetCallback((u8 **)&(*(UnkStruct_02120454_DWC_ShutdownFriendsMatch *)sWork_dwc_main).w->gpConnection, 1, 0, 0);
        gpSetCallback((u8 **)&(*(UnkStruct_02120454_DWC_ShutdownFriendsMatch *)sWork_dwc_main).w->gpConnection, 2, 0, 0);
        gpProcess((u8 **)&(*(UnkStruct_02120454_DWC_ShutdownFriendsMatch *)sWork_dwc_main).w->gpConnection);
        gpDestroy((u8 *)&(*(UnkStruct_02120454_DWC_ShutdownFriendsMatch *)sWork_dwc_main).w->gpConnection);
        (*(UnkStruct_02120454_DWC_ShutdownFriendsMatch *)sWork_dwc_main).w->gpConnection = 0;
    }
    DWCi_ShutdownLogin();
    DWCi_ShutdownFriend();
    DWCi_MatchShutdown();
    DWCi_ShutdownTransport();
    if ((*(UnkStruct_02120454_DWC_ShutdownFriendsMatch *)sWork_dwc_main).w->gt2Socket) {
        gt2CloseSocket((s32)(*(UnkStruct_02120454_DWC_ShutdownFriendsMatch *)sWork_dwc_main).w->gt2Socket);
        (*(UnkStruct_02120454_DWC_ShutdownFriendsMatch *)sWork_dwc_main).w->gt2Socket = 0;
    }
    ((void (*)(u32, void *, u32))DWC_Free)(4, (*(UnkStruct_02120454_DWC_ShutdownFriendsMatch *)sWork_dwc_main).w, 0);
    (*(UnkStruct_02120454_DWC_ShutdownFriendsMatch *)sWork_dwc_main).w = 0;
}

#pragma thumb reset

/* typed view of the context in include/w31/ctx454.h (sWork_dwc_main.p) */

#pragma thumb on
static inline void Tail(void)
{
    if ((*(UnkStruct93_02120454_DWC_ProcessFriendsMatch *)sWork_dwc_main).p->unk39C == 1) {
        if ((*(UnkStruct93_02120454_DWC_ProcessFriendsMatch *)sWork_dwc_main).p->unk360 != 0) {
            ((void (*)(void *))qr2_shutdown)((*(UnkStruct93_02120454_DWC_ProcessFriendsMatch *)sWork_dwc_main).p->unk360);
            (*(UnkStruct93_02120454_DWC_ProcessFriendsMatch *)sWork_dwc_main).p->unk360 = 0;
        }
        (*(UnkStruct93_02120454_DWC_ProcessFriendsMatch *)sWork_dwc_main).p->unk39C = 0;
    }
}

void DWC_ProcessFriendsMatch(void)
{
    DWC_UpdateConnection();
    if ((*(UnkStruct93_02120454_DWC_ProcessFriendsMatch *)sWork_dwc_main).p == 0 || (*(UnkStruct93_02120454_DWC_ProcessFriendsMatch *)sWork_dwc_main).p->state == 0 || DWCi_IsError() != 0) {
        return;
    }
    switch ((*(UnkStruct93_02120454_DWC_ProcessFriendsMatch *)sWork_dwc_main).p->state) {
    case 0:
        break;
    case 1:
        switch (GSIAvailableCheckThink()) {
        case 1:
            gpInitialize((*(UnkStruct93_02120454_DWC_ProcessFriendsMatch *)sWork_dwc_main).p->unk1C, (*(UnkStruct93_02120454_DWC_ProcessFriendsMatch *)sWork_dwc_main).p->unk98, 0x10, 0xb);
            if (((BOOL (*)(void))DWCi_HandleGPError_dwc_main)() != 0) {
                return;
            }
            gpSetCallback((u8 **)(*(UnkStruct93_02120454_DWC_ProcessFriendsMatch *)sWork_dwc_main).p->unk1C, 0, (u32)((void (*)(void))DWCi_GPErrorCallback), 0);
            if (((BOOL (*)(void))DWCi_HandleGPError_dwc_main)() != 0) {
                return;
            }
            gpSetCallback((u8 **)(*(UnkStruct93_02120454_DWC_ProcessFriendsMatch *)sWork_dwc_main).p->unk1C, 3, (u32)((void (*)(void))DWCi_GPRecvBuddyMessageCallback), 0);
            if (((BOOL (*)(void))DWCi_HandleGPError_dwc_main)() != 0) {
                return;
            }
            gpSetCallback((u8 **)(*(UnkStruct93_02120454_DWC_ProcessFriendsMatch *)sWork_dwc_main).p->unk1C, 7, (u32)((void (*)(void))DWCi_GPRecvBuddyAuthCallback), 0);
            if (((BOOL (*)(void))DWCi_HandleGPError_dwc_main)() != 0) {
                return;
            }
            gpSetCallback((u8 **)(*(UnkStruct93_02120454_DWC_ProcessFriendsMatch *)sWork_dwc_main).p->unk1C, 1, (u32)((void (*)(void))DWCi_GPRecvBuddyRequestCallback), 0);
            if (((BOOL (*)(void))DWCi_HandleGPError_dwc_main)() != 0) {
                return;
            }
            gpSetCallback((u8 **)(*(UnkStruct93_02120454_DWC_ProcessFriendsMatch *)sWork_dwc_main).p->unk1C, 2, (u32)((void (*)(void))DWCi_GPRecvBuddyStatusCallback), 0);
            if (((BOOL (*)(void))DWCi_HandleGPError_dwc_main)() != 0) {
                return;
            }
            DWCi_ChangeState(2);
            if (DWCi_LoginAsync() == 0) {
                DWCi_StopLogin(2, -0x4e84);
            }
            break;
        case 2:
            DWCi_StopLogin(3, -0x4e8e);
            return;
        case 3:
            DWCi_StopLogin(4, -0x4e85);
            return;
        }
        break;
    case 2:
        DWCi_LoginProcess();
        break;
    case 3:
        DWCi_FriendProcess();
        DWCi_MatchProcess(FALSE);
        break;
    case 4:
        DWCi_MatchProcess(TRUE);
        DWCi_FriendProcess();
        break;
    case 5:
        DWCi_TransportProcess();
        DWCi_FriendProcess();
        if ((*(UnkStruct93_02120454_DWC_ProcessFriendsMatch *)sWork_dwc_main).p->unk364 == 2 || *(volatile u8 *)&(*(UnkStruct93_02120454_DWC_ProcessFriendsMatch *)sWork_dwc_main).p->unk364 == 3) {
            DWCi_MatchProcess(TRUE);
        } else if ((*(UnkStruct93_02120454_DWC_ProcessFriendsMatch *)sWork_dwc_main).p->unk0 != 0) {
            DWCi_MatchProcess(FALSE);
        }
        break;
    }
    Tail();
}

BOOL DWC_LoginAsync(const u16 *name, u32 a1, u32 a2, u32 a3) {
    u32 len;
    if (name == 0) {
        return FALSE;
    }
    if (DWCi_IsError() || (*(UnkStruct_02120454_DWC_LoginAsync *)sWork_dwc_main).p->state != 0) {
        return FALSE;
    }
    (*(UnkStruct_02120454_DWC_LoginAsync *)sWork_dwc_main).p->loginCallback = (DWCLoginCallback)a2;
    (*(UnkStruct_02120454_DWC_LoginAsync *)sWork_dwc_main).p->loginParam = (void *)a3;
    if (name == 0 || name[0] == 0) {
        len = 0;
    } else {
        MIi_CpuClear16(0, (*(UnkStruct_02120454_DWC_LoginAsync *)sWork_dwc_main).p->playerName, 0x34);
        if (((u32 (*)(const u16 *))DWCi_WStrLen)(name) <= 25) {
            len = ((u32 (*)(const u16 *))DWCi_WStrLen)(name);
        } else {
            len = 25;
        }
        MIi_CpuCopy16(name, (*(UnkStruct_02120454_DWC_LoginAsync *)sWork_dwc_main).p->playerName, len * 2);
    }
    (*(UnkStruct_02120454_DWC_LoginAsync *)sWork_dwc_main).p->playerName[len] = 0;
    if (DWC_GetInetStatus() != 4) {
        DWCi_StopLogin(2, 0xffff1596);
        return FALSE;
    }
    DWCi_ChangeState(1);
    GSIStartAvailableCheck((const char *)(u32)(*(UnkStruct_02120454_DWC_LoginAsync *)sWork_dwc_main).p->gameName);
    return TRUE;
}

BOOL DWC_UpdateServersAsync(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2) {
    if (DWCi_IsError() || (*(UnkStruct_02120454_DWC_UpdateServersAsync *)sWork_dwc_main).p->state < 3 || DWCi_IsUpdatingServers()) {
        return FALSE;
    }
    (*(UnkStruct_02120454_DWC_UpdateServersAsync *)sWork_dwc_main).p->unk78 = a1;
    (*(UnkStruct_02120454_DWC_UpdateServersAsync *)sWork_dwc_main).p->unk7C = a2;
    DWCi_UpdateServersAsync((u32)(*(UnkStruct_02120454_DWC_UpdateServersAsync *)sWork_dwc_main).p->unkD8, (u32)(*(UnkStruct_02120454_DWC_UpdateServersAsync *)sWork_dwc_main).p->unk1D8, (u32)DWCi_UpdateServersCallback, 0, a3, s0, s1, s2);
    return TRUE;
}

BOOL DWC_ConnectToAnybodyAsync(u32 a0, s32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3, u32 s4, u32 s5, u32 s6, u32 s7) {
    if (DWCi_IsError() || (*(UnkStruct_02120454_DWC_ConnectToAnybodyAsync *)sWork_dwc_main).p->state != 3) {
        return FALSE;
    }
    DWCi_InitConnectionList();
    (*(UnkStruct_02120454_DWC_ConnectToAnybodyAsync *)sWork_dwc_main).p->unk80 = a3;
    (*(UnkStruct_02120454_DWC_ConnectToAnybodyAsync *)sWork_dwc_main).p->unk84 = s0;
    DWCi_ChangeState(4);
    DWCi_SetMatchType(0);
    ((void (*)(u32, u8, u32, void *, u32, u32, u32, u32, u32, u32, u32, u32))DWCi_ConnectToAnybodyAsync)(a0, a1 - 1, a2, DWCi_MatchedCallback, 0, s1, s2, s3, s4, s5, s6, s7);
    return TRUE;
}

BOOL DWC_ConnectToFriendsAsync(u32 a0, u8 *list, s32 n, u8 b, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11, u32 a12) {
    u8 out[0x40];
    u8 order[0x40];
    s32 i;
    s32 k;

    if (DWCi_IsError() || (*(UnkStruct_02120454_DWC_ConnectToFriendsAsync *)sWork_dwc_main).w->f24 != 3) {
        return FALSE;
    }
    DWCi_InitConnectionList();
    (*(UnkStruct_02120454_DWC_ConnectToFriendsAsync *)sWork_dwc_main).w->f80 = a4;
    (*(UnkStruct_02120454_DWC_ConnectToFriendsAsync *)sWork_dwc_main).w->f84 = a5;
    DWCi_ChangeState(4);
    DWCi_SetMatchType(1);
    if (list) {
        DWCi_ConnectToFriendsAsync(a0, list, n, (u8)(b - 1), (u32)DWCi_MatchedCallback, 0, a6, a7, a8, a9, a10, a11, a12);
    } else {
        n = 0;
        for (i = 0; i < DWCi_GetFriendListLen(); i++) {
            order[i] = i;
        }
        for (i = 0; i < DWCi_GetFriendListLen(); i++) {
            k = DWCi_GetMathRand32(DWCi_GetFriendListLen() - i);
            out[i] = order[k];
            n++;
            for (; k < DWCi_GetFriendListLen() - i - 1; k++) {
                order[k] = order[k + 1];
            }
        }
        DWCi_ConnectToFriendsAsync(a0, out, n, (u8)(b - 1), (u32)DWCi_MatchedCallback, 0, a6, a7, a8, a9, a10, a11, a12);
    }
    return TRUE;
}

BOOL DWC_SetupGameServer(u32 a0, s32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3, u32 s4) {
    if (DWCi_IsError() || (*(UnkStruct_02120454_DWC_SetupGameServer *)sWork_dwc_main).p->state != 3) {
        return FALSE;
    }
    DWCi_InitConnectionList();
    (*(UnkStruct_02120454_DWC_SetupGameServer *)sWork_dwc_main).p->unk80 = a2;
    (*(UnkStruct_02120454_DWC_SetupGameServer *)sWork_dwc_main).p->unk84 = a3;
    DWCi_ChangeState(4);
    DWCi_SetMatchType(2);
    ((void (*)(u32, u8, void *, u32, u32, u32, u32, u32, u32))DWCi_SetupGameServer)(a0, a1 - 1, DWCi_MatchedCallback, 0, s0, s1, s2, s3, s4);
    return TRUE;
}

BOOL DWC_ConnectToGameServerAsync(u32 a0, s32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3, u32 s4) {
    GPBuddyStatus info;
    s32 handle = -1;
    char buf[4];
    s32 id;
    u8 v;
    u8 w;
    if (DWCi_IsError() || (*(UnkStruct_02120454_DWC_ConnectToGameServerAsync *)sWork_dwc_main).p->state != 3) {
        return FALSE;
    }
    DWCi_InitConnectionList();
    (*(UnkStruct_02120454_DWC_ConnectToGameServerAsync *)sWork_dwc_main).p->unk80 = a2;
    (*(UnkStruct_02120454_DWC_ConnectToGameServerAsync *)sWork_dwc_main).p->unk84 = a3;
    DWCi_ChangeState(4);
    id = DWCi_GetProfileIDFromList(a1);
    if (id == 0 || !((BOOL (*)(void *, s32))gpIsBuddy)((u8 *)(*(UnkStruct_02120454_DWC_ConnectToGameServerAsync *)sWork_dwc_main).p + 0x1c, id)) {
        id = 0xb;
        goto fail;
    }
    ((void (*)(void *, s32, s32 *))gpGetBuddyIndex)((u8 *)(*(UnkStruct_02120454_DWC_ConnectToGameServerAsync *)sWork_dwc_main).p + 0x1c, id, &handle);
    ((void (*)(void *, s32, GPBuddyStatus *))gpGetBuddyStatus)((u8 *)(*(UnkStruct_02120454_DWC_ConnectToGameServerAsync *)sWork_dwc_main).p + 0x1c, handle, &info);
    if (info.status != 6) {
        id = 0xb;
        goto fail;
    }
    buf[0] = '0';
    if (DWCi_IsBuddyStatusLocked((u8 *)&info)) {
        id = 0x14;
        goto fail;
    }
    DWC_GetCommonValueString(data_0210ebc8, buf, info.statusString, 0x2f);
    v = (u8)strtoul(buf, NULL, 10);
    DWC_GetCommonValueString(data_0210ebcc, buf, info.statusString, 0x2f);
    w = (u8)strtoul(buf, NULL, 10);
    if (w == v) {
        id = 0xc;
        goto fail;
    }
    DWCi_SetMatchType(3);
    DWCi_ConnectToGameServerAsync(a0, id, (u32)DWCi_MatchedCallback, 0, s0, s1, s2, s3, s4);
    return TRUE;
fail:
    DWCi_SetError(id, 0);
    ((void (*)(s32, u32, u32, u32, u32, u32))(*(UnkStruct_02120454_DWC_ConnectToGameServerAsync *)sWork_dwc_main).p->unk80)(id, 0, 1, 0, 0, (*(UnkStruct_02120454_DWC_ConnectToGameServerAsync *)sWork_dwc_main).p->unk84);
    if ((*(UnkStruct_02120454_DWC_ConnectToGameServerAsync *)sWork_dwc_main).p != NULL && (*(UnkStruct_02120454_DWC_ConnectToGameServerAsync *)sWork_dwc_main).p->state == 4) {
        DWCi_ChangeState(3);
        DWCi_SetMatchGPStatus(1);
    }
    return TRUE;
}

s32 DWC_SetConnectionClosedCallback(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)sWork_dwc_main + 0x4);
    if (t0 == 0) {
        return 0;
    }
    *(u32 *)(t0 + 0x88) = p0;
    *(u32 *)(*(u32 *)((u8 *)sWork_dwc_main + 0x4) + 0x8c) = p1;
    return 1;
}

s32 DWC_CloseAllConnectionsHard(void) {
    s32 found = FALSE;
    s32 i;
    UnkCtx_02120454 *p;
    ((u8 *)(*(UnkStruct_02120454_DWC_CloseAllConnectionsHard *)sWork_dwc_main).p)[0xb05] = 1;
    if (DWCi_CancelMatching()) {
        return 1;
    }
    if ((*(UnkStruct_02120454_DWC_CloseAllConnectionsHard *)sWork_dwc_main).p == NULL || DWCi_IsError() ||
        ((*(UnkStruct_02120454_DWC_CloseAllConnectionsHard *)sWork_dwc_main).p->state != 4 && (*(UnkStruct_02120454_DWC_CloseAllConnectionsHard *)sWork_dwc_main).p->state != 5)) {
        return -1;
    }
    for (i = 0; i < 32; i++) {
        if (((void * *)sConnections_dwc_main)[i] != NULL) {
            found = TRUE;
            break;
        }
    }
    if (!found) {
        DWCi_NodeInfoList_GetCount();
        DWCi_SetMatchGPStatus(1);
        DWCi_FreeNatNegotiation();
        DWCi_ChangeState(3);
        DWCi_ClearHostedGroup();
        DWCi_NodeInfoList_Clear();
        DWCi_SetMatchStatus(0);
        DWCi_CloseMatching();
        return 1;
    }
    ((u8 *)(*(UnkStruct_02120454_DWC_CloseAllConnectionsHard *)sWork_dwc_main).p)[0x2d] = 1;
    gt2CloseAllConnectionsHard((u8 *)(*(UnkStruct_02120454_DWC_CloseAllConnectionsHard *)sWork_dwc_main).p->unk0);
    while (DWCi_NodeInfoList_GetCount() > 1) {
        for (i = 0; i < DWCi_NodeInfoList_GetCount(); i++) {
            DWCMatchSynNode *e = (DWCMatchSynNode *)DWCi_NodeInfoList_GetByIndex(i);
            if (e->aidAndPrivate != (*(UnkStruct_02120454_DWC_CloseAllConnectionsHard *)sWork_dwc_main).p->unk64) {
                DWCi_ProcessConnectionClosed(0, 0, 1, e->attemptUserData[2]);
            }
        }
    }
    ((u8 *)(*(UnkStruct_02120454_DWC_CloseAllConnectionsHard *)sWork_dwc_main).p)[0x2d] = 0;
    DWCi_NodeInfoList_Clear();
    DWCi_SetMatchStatus(0);
    DWCi_CloseMatching();
    if (DWC_GetState() != 3) {
        DWCi_FreeNatNegotiation();
        DWCi_ChangeState(3);
        DWCi_ClearHostedGroup();
    }
    return 0;
}

s32 DWC_CloseConnectionHard(s32 p0) {
    s32 t0 = DWC_IsServerMyself();
    if (t0 != 0) {
        s32 t1 = DWCi_CloseConnectionHardByAid(p0);
        return t1;
    }
    return -3;
}

s32 DWC_GetNumConnectionHost(void) {
    if ((*(UnkStruct_02120454_DWC_GetNumConnectionHost *)sWork_dwc_main).p == 0 || !DWCi_IsNodeListValid()) {
        return 0;
    }
    return DWCi_NodeInfoList_GetCount();
}

u8 DWC_GetMyAID(void) {
    u8 *r;
    if ((*(UnkStruct_02120454_DWC_GetMyAID *)sWork_dwc_main).p == 0 || !DWCi_IsNodeListValid()) {
        return 0xff;
    }
    r = (u8 *)DWCi_NodeInfoList_GetByProfileId((*(UnkStruct_02120454_DWC_GetMyAID *)sWork_dwc_main).p->unk64);
    if (r == 0) {
        return 0xff;
    }
    return r[0x16];
}

s32 DWC_GetAIDList(u8 **out) {
    s32 i;
    if ((*(UnkStruct_02120454_DWC_GetAIDList *)sWork_dwc_main).p == 0 || !DWCi_IsNodeListValid()) {
        return 0;
    }
    MI_CpuFill8(sAidList_dwc_main, 0, 0x20);
    for (i = 0; i < DWCi_NodeInfoList_GetCount(); i++) {
        sAidList_dwc_main[i] = ((u8 * (*)(s32))DWCi_NodeInfoList_GetByIndex)(i)[0x16];
    }
    *out = sAidList_dwc_main;
    return DWCi_NodeInfoList_GetCount();
}

s32 DWC_GetAIDBitmap(void) {
    u8 *list;
    s32 n;
    if ((*(UnkStruct_02120454_DWC_GetAIDBitmap *)sWork_dwc_main).p == 0 || !DWCi_IsNodeListValid()) {
        return 0;
    }
    n = DWC_GetAIDList(&list);
    return DWCi_AidListToBitmap(list, n);
}

s32 DWC_IsValidAID(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)sWork_dwc_main + 0x4);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = ((s32 (*)())DWC_GetMyAID)(t0);
    if ((s32)p0 == t1) {
        return 0;
    }
    s32 t2 = ((s32 (*)())DWCi_NodeInfoList_GetByAid)(p0);
    if (t2 != 0) {
        return 1;
    }
    return 0;
}

s32 DWC_GetState(void) {
    s32 t0 = *(u32 *)((u8 *)sWork_dwc_main + 0x4);
    if (t0 != 0) {
        return *(u32 *)((u8 *)t0 + 0x24);
    }
    return 0;
}

u8 DWC_GetServerAID(void) {
    u8 *p = (u8 *)(*(UnkStruct_02120454_DWC_GetServerAID *)sWork_dwc_main).p;
    s32 st;
    u8 *r;
    if (p == 0 || (st = *(s32 *)(p + 0x96c)) == 0 || st == 9 || st == 10 || st == 11 || p[0x35d] == 0 || p[0x366] == 0) {
        return 0xff;
    }
    r = (u8 *)DWCi_NodeInfoList_GetByIndex(0);
    if (r == 0) {
        return 0xff;
    }
    return r[0x16];
}

s32 DWC_IsServerMyself(void) {
    s32 t0 = *(u32 *)((u8 *)sWork_dwc_main + 0x4);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = ((s32 (*)())DWC_GetServerAID)(t0);
    if (t1 == 0xff) {
        return 0;
    }
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_main + 0x4) + 0x366) == 2) {
        return 1;
    }
    return 0;
}

s32 DWCi_GT2Startup(void) {
    s32 r;
    UnkCtx_02120454 *q;
    u16 k;
    u32 h;
    if ((*(UnkStruct_02120454_DWCi_GT2Startup *)sWork_dwc_main).p->unk0 != 0) {
        return 0;
    }
    k = DWCi_GetMathRand32(0x4000) + 0xc000;
    q = (*(UnkStruct_02120454_DWCi_GT2Startup *)sWork_dwc_main).p;
    h = (u32)gt2AddressToString(0, k, 0);
    r = gt2CreateSocket((*(UnkStruct_02120454_DWCi_GT2Startup *)sWork_dwc_main).p, (const char *)h, q->unk14, q->unk18, (s32)DWCi_GT2SocketErrorCallback);
    if (((BOOL (*)(void))DWCi_HandleGT2Error_dwc_main)()) {
        return r;
    }
    ((void (*)(u32, void *))gt2Listen)((*(UnkStruct_02120454_DWCi_GT2Startup *)sWork_dwc_main).p->unk0, DWCi_GT2ConnectAttemptCallback);
    gt2SetUnrecognizedMessageCallback((u8 *)(*(UnkStruct_02120454_DWCi_GT2Startup *)sWork_dwc_main).p->unk0, (s32)DWCi_GT2UnrecognizedMessageCallback);
    return r;
}

void *DWCi_GetGT2ConnectionByAid(u32 id) {
    s32 i;
    if ((*(UnkStruct_02120454_DWCi_GetGT2ConnectionByAid *)sWork_dwc_main).f4 == 0) {
        return NULL;
    }
    for (i = 0; i < 0x20; i++) {
        if (((void * *)sConnections_dwc_main)[i] != NULL && id == ((UnkStruct_02091a04 * (*)(void *))gt2GetConnectionData)(((void * *)sConnections_dwc_main)[i])->f1) {
            return ((void * *)sConnections_dwc_main)[i];
        }
    }
    return NULL;
}

s32 DWCi_GetConnectionAid(void) {
    s32 t0 = ((s32 (*)())gt2GetConnectionData)();
    if (t0 != 0) {
        return *(u8 *)((u8 *)t0 + 0x1);
    }
    return 0xff;
}

s32 DWCi_GetFreeConnectionIndex(void) {
    s32 i;
    for (i = 0; i < 0x20; i++) {
        if (((void * *)sConnections_dwc_main)[i] == 0) {
            return i;
        }
    }
    return -1;
}

void DWCi_InitConnectionList(void) {
    MIi_CpuClear32(0, sConnections_dwc_main, 0x80);
    MIi_CpuClear32(0, sConnectionRecords_dwc_main, 0x100);
}

s32 DWCi_GetConnectionEntry(s32 p0) {
    return ((s32)sConnections_dwc_main + ((s32)p0 << 2));
}

void *DWCi_GetConnectionEntryByProfileId(s32 v) {
    s32 i;
    for (i = 0; i < 0x20; i++) {
        if (((void * *)sConnections_dwc_main)[i] != NULL && v == ((UnkStruct_02091a04 * (*)(void *))gt2GetConnectionData)(((void * *)sConnections_dwc_main)[i])->f4) {
            return (void *)DWCi_GetConnectionEntry(i);
        }
    }
    return NULL;
}

s32 DWCi_GetConnectionRecord(s32 p0) {
    return ((s32)sConnectionRecords_dwc_main + ((s32)p0 << 3));
}

BOOL DWCi_IsAidConnected(u32 id) {
    s32 i;
    for (i = 0; i < 0x20; i++) {
        if (((void * *)sConnections_dwc_main)[i] != NULL && id == ((UnkStruct_02091a04 * (*)(void *))gt2GetConnectionData)(((void * *)sConnections_dwc_main)[i])->f1) {
            return TRUE;
        }
    }
    return FALSE;
}

void DWCi_ChangeState(s32 p0) {
    *(u32 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_main + 0x4) + 0x28) = *(u32 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_main + 0x4) + 0x24);
    *(u32 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_main + 0x4) + 0x24) = p0;
}

s32 DWCi_DeleteNodeByAid(s32 p0) {
    s32 t0 = ((s32 (*)())DWCi_NodeInfoList_GetByAid)();
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = *(u32 *)t0;
    ((s32 (*)())DWCi_NodeInfoList_RemoveByAid)(p0);
    return t1;
}

u32 DWCi_AidListToBitmap(const u8 *p, s32 n) {
    u32 mask = 0;
    s32 i;
    for (i = 0; i < n; i++) {
        mask |= 1 << p[i];
    }
    return mask;
}

s32 DWCi_HandleGPError_dwc_main(s32 res) {
    s32 code;
    s32 err;
    W32Ctx *ctx;
    if (res == 0) {
        return 0;
    }
    switch (res) {
    case 1:
        code = 9;
        err = -1;
        break;
    case 2:
        code = 9;
        err = -2;
        break;
    case 3:
        code = 6;
        err = -10;
        break;
    case 4:
        code = 6;
        err = -20;
        break;
    }
    ctx = (*(W32Root_DWCi_HandleGPError_dwc_main *)sWork_dwc_main).p;
    switch (ctx->state) {
    case 1:
        err -= 61000;
        DWCi_StopLogin(code, err);
        break;
    case 2:
        err -= 61000;
        if (ctx->unk94 < 1) {
            DWCi_StopLogin(code, err);
        }
        break;
    case 4:
        err -= 81000;
        DWCi_StopMatchingWithError(code, err);
        break;
    default:
        err -= 91000;
        break;
    }
    DWCi_StopFriendProcess(code, err);
    return res;
}

s32 DWCi_HandleGT2Error_dwc_main(s32 res) {
    s32 code;
    s32 err;
    if (res == 0) {
        return 0;
    }
    switch (res) {
    case 1:
        code = 9;
        err = -1;
        break;
    case 2:
    case 5:
        code = 0;
        err = 0;
        res = 0;
        break;
    case 3:
        code = 6;
        err = -10;
        break;
    case 4:
        code = 6;
        err = -30;
        break;
    case 6:
        code = 6;
        err = -70;
        break;
    case 7:
        code = 6;
        err = -80;
        break;
    }
    if (code != 0) {
        DWCi_StopLogin(code, err - 67000);
    }
    return res;
}

s32 DWCi_CloseConnectionHardByAid(u32 id) {
    void *p;
    DWCNode *q;
    if ((*(W32Root_DWCi_CloseConnectionHardByAid *)sWork_dwc_main).p == NULL || DWCi_IsError() ||
        ((*(W32Root_DWCi_CloseConnectionHardByAid *)sWork_dwc_main).p->state != 4 && (*(W32Root_DWCi_CloseConnectionHardByAid *)sWork_dwc_main).p->state != 5)) {
        return -1;
    }
    p = DWCi_GetGT2ConnectionByAid(id);
    if (p == NULL) {
        q = ((DWCNode * (*)(u32))DWCi_NodeInfoList_GetByAid)(id);
        if (q == NULL) {
            return -2;
        }
        DWCi_ProcessConnectionClosed(0, 0, 1, q->aid);
        return 0;
    }
    gt2CloseConnectionHard((s32)p);
    return 0;
}

void DWCi_LoginCallback(s32 p0, s32 p1) {
    if ((s32)p0 == 0) {
        *(u32 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_main + 0x4) + 0x64) = p1;
        DWCi_ChangeState(3);
        DWCi_InitGPProcessCount();
    } else {
        DWCi_ChangeState(0);
    }
    s32 t0 = *(u32 *)((u8 *)sWork_dwc_main + 0x4);
    s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_main + 0x4) + 0x70);
    if (t1 != 0) {
        ((s32 (*)())t1)(p0, p1, *(u32 *)((u8 *)t0 + 0x74), t1);
    }
}

void DWCi_UpdateServersCallback(s32 p0, s32 p1) {
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_main + 0x4) + 0x78))(p0, p1, *(u32 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_main + 0x4) + 0x7c));
}

void DWCi_MatchedCallback(s32 a, s32 b, s32 c, s32 d, s32 e) {
    DWCMain *ctx;
    if (a == 0 && b != 0) {
        if ((*(W32Root_DWCi_MatchedCallback *)sWork_dwc_main).p->matchControl.state == 0) {
            DWCi_ChangeState(3);
            DWCi_ClearHostedGroup();
        }
    } else if (a == 0) {
        DWCi_ChangeState(5);
    }
    ctx = (*(W32Root_DWCi_MatchedCallback *)sWork_dwc_main).p;
    if (ctx->matchControl.isMatchedCallbackMuted == 0) {
        ctx->matchedCallback(a, b, c, d, e, ctx->matchedParam);
    }
    if (a != 0 && (*(W32Root_DWCi_MatchedCallback *)sWork_dwc_main).p != NULL && (u32)((*(W32Root_DWCi_MatchedCallback *)sWork_dwc_main).p->state - 4) <= 1) {
        DWCi_ChangeState(3);
    }
}

void DWCi_GPErrorCallback(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p1 + 0x4);
    if (t0 != 0x603) {
        if (t0 != 0x901) {
            if (t0 != 0xb01) {
                ((s32 (*)())DWCi_HandleGPError_dwc_main)(3, t0);
            }
        }
    }
}

void DWCi_GPRecvBuddyMessageCallback(u32 a0, u32 *a1) {
    char buf[12] = {0};
    char *s = (char *)a1[2];
    u32 n;
    UnkCtx_02120454 *p;
    if (memcmp(s, data_0210ebd0, strlen(data_0210ebd0)) != 0) {
        return;
    }
    s += strlen(data_0210ebd0);
    n = strchr(s, 'v') - s;
    strncpy(buf, s, n);
    if (n > 10) {
        return;
    }
    if (strtoul(buf, NULL, 10) != 0x5a) {
        return;
    }
    s += n + 1;
    if (memcmp(s, data_0210ebd8, strlen(data_0210ebd8)) != 0) {
        return;
    }
    p = (*(UnkStruct_02120454_DWCi_GPRecvBuddyMessageCallback *)sWork_dwc_main).p;
    if (p->state == 4 ||
        (p->state == 5 && (((u8 *)p)[0x364] == 2 || ((volatile u8 *)p)[0x364] == 3))) {
        DWCi_ProcessGPMatchCommand(a0, a1[0], s + strlen(data_0210ebd8));
    }
}

void DWCi_GT2ReceivedCallback_dwc_main(s32 p0, s32 p1, s32 p2, s32 p3) {
    DWCi_RecvPacket(p0, p1, p2, p3);
}

#pragma thumb reset

/* typed view of the context in include/w31/ctx454.h (sWork_dwc_main.p) */

#pragma thumb on
void DWCi_ProcessConnectionClosed(u32 a0, s32 kind, BOOL flag, u8 idx)
{
    u8 id;
    u32 v = 0;
    s32 code;
    BOOL b18 = FALSE;
    BOOL b14;
    s32 err;
    UnkEnt93_020ad778 *e;
    s32 i;
    DWCNodeInfo *q;

    if (DWCi_IsMatchShutdown() != 0) {
        return;
    }
    switch (kind) {
    case 0:
    case 1:
        err = 0;
        code = 0;
        break;
    case 2:
    case 3:
        err = 6;
        code = -7600;
        break;
    case 4:
        err = 9;
        code = -7601;
        break;
    }
    if (err == 0) {
        if (flag == 0) {
            e = ((UnkEnt93_020ad778 * (*)(u32))gt2GetConnectionData)(a0);
            if (e == 0) {
                return;
            }
            id = e->b1;
        } else {
            id = idx;
        }
        if (DWCi_NodeInfoList_GetByAid(id)) {
            b14 = TRUE;
        } else {
            b14 = FALSE;
        }
        if (flag == 0) {
            DWCi_ClearTransConnection(id);
        }
        if (((DWCNodeInfo * (*)(void))DWCi_NodeInfoList_GetHost)() != 0 && id == ((DWCNodeInfo * (*)(void))DWCi_NodeInfoList_GetHost)()->aid) {
            b18 = TRUE;
        }
        v = DWCi_DeleteNodeByAid(id);
        (*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.suspendBitmap &= ~(1 << id);
        if ((*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.isSuspendRunning != 0 && b18 != 0 && DWCi_IsSelfHost() == 0) {
            (*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.isSuspendRestartNeeded = 1;
        }
        if (v == 0) {
            v = ((UnkEnt93_020ad778 * (*)(u32))gt2GetConnectionData)((u32)DWCi_GetGT2ConnectionByAid(id))->unk4;
        }
        if (flag == 0) {
            ((u32 *)sConnections_dwc_main)[e->b0] = 0;
        }
    }
    if ((*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.isUnlocked == 1 && DWC_IsServerMyself() != 0) {
        (*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.isUnlocked = 1;
    } else if ((*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.matchType == 3 || *(volatile u8 *)&(*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.matchType == 2) {
        (*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.isUnlocked = 0;
    } else {
        if (DWC_GetNumConnectionHost() == 1) {
            (*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.isUnlocked = 1;
        } else {
            (*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.isUnlocked = 0;
        }
    }
    if (DWCi_IsSelfHost() != 0) {
        (*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.migrateTargetBitmap = 0;
        for (i = 0; i < DWCi_NodeInfoList_GetCount();) {
            q = ((DWCNodeInfo * (*)(s32))DWCi_NodeInfoList_GetByIndex)(i);
            if (q->profileId != (*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.profileId && DWCi_GetGT2ConnectionByAid(q->aid) == 0) {
                if ((*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->closedCallback != 0) {
                    (*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->closedCallback(err, kind == 0, b18, q->aid, DWCi_GetFriendListIndex(q->profileId), (*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->closedParam);
                }
                DWCi_DeleteNodeByAid(q->aid);
            } else {
                (*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.migrateTargetBitmap |= 1 << ((DWCNodeInfo * (*)(s32))DWCi_NodeInfoList_GetByIndex)(i)->aid;
                i++;
            }
        }
    }
    if (kind != 0 && DWC_IsServerMyself() == 1) {
        (*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.bitmapSendTick = 0;
        if (DWCi_IsFullmeshTopology() != 0 && (*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.state == 0x10 && (*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.sentCommand.command == 8) {
            (*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.sentCommand.sendTick = 0;
        }
    }
    if ((*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->isClosingAll == 0 && (*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->state == 5 && b14 == 0) {
        if ((*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.role == 2 && err == 0) {
            ((void (*)(s32))DWCi_SetMatchGPStatus)(-1);
            ((void (*)(u32))DWCi_RestartAfterClientClosed)(v);
        }
        return;
    }
    if (((BOOL (*)(s32, s32, u32))DWCi_ProcessClosedInMatching)(err, code, v) != 0) {
        return;
    }
    if (err != 0) {
        DWCi_SetError(err, code - 80000);
        return;
    }
    if ((*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.role == 2) {
        if ((*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->isClosingAll == 0) {
            ((void (*)(s32))DWCi_SetMatchGPStatus)(-1);
        } else if (DWCi_NodeInfoList_GetCount() == 1) {
            ((void (*)(s32))DWCi_SetMatchGPStatus)(1);
        }
    } else if (DWCi_NodeInfoList_GetCount() == 1) {
        ((void (*)(s32))DWCi_SetMatchGPStatus)(1);
    }
    if ((*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.hostState == 2) {
        ((void (*)(void *))qr2_send_statechanged)((*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.qr2);
    }
    if ((*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->closedCallback != 0 && b14 != 0) {
        (*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->closedCallback(err, kind == 0, b18, id, DWCi_GetFriendListIndex(v), (*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->closedParam);
    }
    if ((*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->isClosingAll != 0 || (*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.role != 2) {
        if (((s32 (*)(void))DWCi_StopMeshMaking)() == 1) {
            DWCi_SetMatchStatus(1);
        }
        if (DWCi_NodeInfoList_GetCount() == 1) {
            if ((*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->isClosingAll != 0) {
                DWCi_FreeNatNegotiation();
                DWCi_ChangeState(3);
                DWCi_ClearHostedGroup();
                (*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.hostState = 0;
                return;
            }
            DWCi_SetMatchStatus(0xb);
            return;
        }
        if ((*(UnkStruct93_02120454_DWCi_ProcessConnectionClosed *)sWork_dwc_main).p->matchControl.role == 3 && b18 != 0 && DWCi_NodeInfoList_GetCount() >= 1) {
            if (DWCi_NodeInfoList_GetCount() == 1 && DWCi_CanMigrateHost() != 0) {
                DWCi_SetMatchStatus(0xb);
                return;
            }
            DWCi_SetMatchStatus(9);
        }
    }
}

void DWCi_GT2ClosedCallback(s32 p0, s32 p1) {
    DWCi_ProcessConnectionClosed(p0, p1, 0, 0xff);
}

void DWCi_GT2PingCallback_dwc_main(void) {
    ((s32 (*)())DWCi_RecvPing)();
}

void DWCi_GT2SocketErrorCallback(void) {
    ((s32 (*)())gt2GetSocketSOCKET)();
    s32 t0 = GOAGetLastError();
    *(u32 *)sWork_dwc_main = t0;
    DWCi_SetError(9, 0xfffe8515);
    *(u32 *)*(u32 *)((u8 *)sWork_dwc_main + 0x4) = 0;
}

void DWCi_SetMatchType(s32 p0) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_main + 0x4) + 0x365) = p0;
    *(u32 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_main + 0x4) + 0xae8) = 0;
}

s32 DWCi_GetServerAid(void) {
    s32 t0 = DWC_GetServerAID();
    s32 v1 = t0;
    if (t0 == 0xff) {
        s32 t2 = DWCi_NodeInfoList_GetByIndex(0);
        s32 v3 = v1;
        if (t2 != 0) {
            v3 = *(u8 *)((u8 *)t2 + 0x16);
        }
        v1 = v3;
    }
    return v1;
}

BOOL DWCi_IsNodeListValid(void) {
    BOOL r = TRUE;
    u8 *ctx = (u8 *)(*(W32Root_DWCi_IsNodeListValid *)sWork_dwc_main).p;
    if (ctx[0x365] != 2 && ctx[0x35d] == 0) {
        r = FALSE;
    }
    return r;
}

#pragma thumb reset

