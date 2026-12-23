#ifndef GAME_NETWORK_NETMANAGER_H
#define GAME_NETWORK_NETMANAGER_H

#include <nitro/types.h>
#include "base.h"
#include "game/Network/NetEventQueue.h"

typedef struct MultibootParent MultibootParent;
typedef struct NetEventQueue NetEventQueue;
typedef struct NetHeap NetHeap;
typedef struct NetLink NetLink;
typedef struct NetManager NetManager;
typedef struct NetSession NetSession;
typedef struct RequestLimiter RequestLimiter;
typedef struct UnkMgr_w11 UnkMgr_w11;
typedef struct UnkStruct_02043124 UnkStruct_02043124;
typedef struct UnkStruct_020431e4_NetManager_SendData UnkStruct_020431e4_NetManager_SendData;
typedef struct UnkStruct_020431f4_NetManager_SendPacket UnkStruct_020431f4_NetManager_SendPacket;
typedef struct WfcLink WfcLink;
typedef struct WfsShare WfsShare;
typedef struct WirelessClientLink WirelessClientLink;
typedef struct WirelessHostLink WirelessHostLink;

struct NetManager {
    /* 000 */ NetHeap *heap;  /* 4c000 bytes */
    /* 004 */ NetSession *session;
    /* 008 */ void *linkMemory;  /* block of the active link */
    /* 00c */ void *wfsShareMemory;
    /* 010 */ void *multibootParentMemory;
    /* 014 */ MultibootParent *multibootParent;
    /* 018 */ WfcLink *wfcLink;
    /* 01c */ WirelessHostLink *hostLink;  /* WM parent, size 31e4 */
    /* 020 */ WfsShare *wfsShare;
    /* 024 */ WirelessClientLink *clientLink;  /* WM child, size 3f1c */
    /* 028 */ NetLink *link;  /* the active one of the three */
    /* 02c */ u8 wereWfcSettingsErased;  /* 1 when DWC_InitForProduction returned 3, DWC_INIT_RESULT_DESTROY_OTHER_SETTING */
    /* 02d */ u8 isDwcInitialised;
    /* 02e */ u8 pad_2e[2];
    /* 030 */ NetEventQueue events;
    /* 03c */ RequestLimiter *requestLimiter;  /* size 2c, ctor RequestLimiter_ctor (seg14) */
};

typedef void (*UnkCb_020430ec)(void *, void *);

#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_02108134;

NetManager *NetManager_ctor(NetManager *o);
u8 NetManager_EnsureDwcInit(NetManager *p);
s32 NetManager_InitDwc(s32 p0);
void NetManager_ClearDwcInitResult(s32 p0);
BOOL NetManager_StartWfcLink(UnkMgr_w11 *o, u32 arg);
BOOL NetManager_StartHostLink(UnkMgr_w11 *o, u8 a, u8 b);
BOOL NetManager_StartMultibootHost(UnkMgr_w11 *o);
s32 NetManager_GetWfcLink(u8 *p0);
s32 NetManager_GetHostLink(u8 *p0);
s32 NetManager_GetMultibootParent(u8 *p0);
BOOL NetManager_CreateWfsShare(UnkMgr_w11 *o);
s32 NetManager_GetWfsShare(u8 *p0);
BOOL NetManager_StartClientLink(UnkMgr_w11 *o);
s32 NetManager_GetClientLink(u8 *p0);
s32 NetManager_GetLinkType(u8 *p0);
/* The type of a link to another console. Clocks and pause follow it: a local two-player game has
 * a session, but one clock, and may stop like a single-player race. */
#ifdef PLATFORM_DC
#define NetManager_GetRemoteLinkType(manager) 0
#else
#define NetManager_GetRemoteLinkType(manager) NetManager_GetLinkType(manager)
#endif
s32 NetManager_Stop(u8 *p0);
BOOL NetManager_IsStopped(UnkMgr_w11 *o, BOOL force);
void NetManager_Update(UnkMgr_w11 *o);
void NetManager_DispatchEvents(u8 *o, void *ctx, UnkCb_020430ec cb);
void NetManager_unk_02043120(void);
void NetManager_ClearEvents(UnkStruct_02043124 *o);
s32 NetManager_GetSession(u8 *p0);
s32 NetManager_GetLinkLevel(u8 *p0);
s32 NetManager_GetLinkState(u8 *p0);
void NetManager_RunWfcUtility(void **o);
void NetManager_SendData(UnkStruct_020431e4_NetManager_SendData *p, s32 a, s32 b, s32 c);
void NetManager_SendPacket(UnkStruct_020431f4_NetManager_SendPacket *p, s32 a, s32 b, s32 c);
void *NetManager_DwcAlloc(void *self, u32 size, u32 align);
void NetManager_DwcFree(void *self, void *p);

#ifdef __cplusplus
}
#endif

#endif /* GAME_NETWORK_NETMANAGER_H */
