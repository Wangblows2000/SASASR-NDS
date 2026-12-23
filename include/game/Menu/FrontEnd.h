#ifndef GAME_MENU_FRONTEND_H
#define GAME_MENU_FRONTEND_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Resource/ParamFile.h"
#include "engine/Script/ScriptVm.h"
#include "libs/NitroSDK/wfs/wfs_child.h"
#include "libs/NitroSDK/wm/wm_mp.h"

typedef struct FriendKeyMessage FriendKeyMessage;
typedef struct FrontEnd FrontEnd;
typedef struct FrontEndEvent FrontEndEvent;
typedef struct FrontEndHost FrontEndHost;
typedef struct FrontEndPlayer FrontEndPlayer;
typedef struct LobbyPlayer LobbyPlayer;
typedef struct MIAllocator MIAllocator;
typedef struct NetGameInfo NetGameInfo;
typedef struct ScriptVariant ScriptVariant;
typedef struct UnkEnt_0204a2fc UnkEnt_0204a2fc;
typedef struct UnkEnt_0204a4f4 UnkEnt_0204a4f4;
typedef struct UnkStruct_0204a2fc UnkStruct_0204a2fc;
typedef struct UnkStruct_0204a4f4 UnkStruct_0204a4f4;
typedef struct WFSChildContext WFSChildContext;
typedef struct WFSParentContext WFSParentContext;
typedef struct WFSiWork WFSiWork;
typedef struct WMStatus WMStatus;

typedef enum WFSiEvent {
    WFSI_EVENT_END = 0,
    WFSI_EVENT_START = 1,
    WFSI_EVENT_CONNECT = 2,
    WFSI_EVENT_DISCONNECT = 3,
    WFSI_EVENT_SEND = 4,
    WFSI_EVENT_RECEIVE = 5
} WFSiEvent;

typedef enum MilesRate {
    MILES_PER_10_DISTANCE = 10,
    MILES_PER_RIVAL = 1000,
    MILES_PER_POINT = 100,
    MILES_PERSONAL_BEST = 2000,
    MILES_PER_STAR = 1000,
    MILES_STARRING_MISSION = 20000
} MilesRate;

struct NetGameInfo {
    /* 000 */ struct { u16 name[11]; } players[4];  /* 16 bytes each */
    /* 058 */ u16 flags;  /* bit 0: single-card game, not listed */
    /* 05a */ u16 playerCount;  /* 4 at the start */
    /* 05c */ u16 singleCardSetup;  /* four 4-bit fields; owner is seg15/16 */
    /* 05e */ u8 unk_5e[0x12];
};

struct FrontEndHost {
    /* 000 */ u32 id;  /* passed to WirelessClientLink_RequestConnect */
    /* 004 */ u8 unk_4;
    /* 005 */ u8 isEntryClosed;
    /* 006 */ u8 pad_6[0x2];
    /* 008 */ NetGameInfo gameInfo;
};

struct FrontEndEvent {
    /* 000 */ StringKey key;
    /* 004 */ ScriptVariant value;
};

struct FrontEndPlayer {
    /* 000 */ u8 id;
    /* 001 */ u8 pad_1[0x3];
    /* 004 */ LobbyPlayer *buffers[2];
};

struct FrontEnd {
    /* 000 */ u32 hostCount;
    /* 004 */ FrontEndHost hosts[16];
    /* 784 */ u8 unk_784;  /* 1, never read here */
    /* 785 */ u8 pad_785[0x3];
    /* 788 */ u32 serverRefreshFrame;  /* VBlank count of the last online server refresh, every 1800 frames */
    /* 78c */ u8 unk_78c;  /* set by the native that starts a wireless game (0204f4ac): put 4 into NetGameInfo+5a and update the beacon */
    /* 78d */ u8 gameInfoDirty;
    /* 78e */ u8 pad_78e[0x2];
    /* 790 */ u32 syncedMask;
    /* 794 */ u8 isSynced;
    /* 795 */ u8 clearEvents;
    /* 796 */ u8 pad_796[0x2];
    /* 798 */ u32 postedCount;
    /* 79c */ FrontEndEvent posted[16];
    /* 85c */ FrontEndEvent events[16];
    /* 91c */ u32 sendBuffer;  /* index into buffers, always 1 */
    /* 920 */ FrontEndPlayer players[4];
};

struct LobbyPlayer {
    /* 000 */ u8 syncState[4];  /* 7 bits + 80h = everybody agrees (seg15) */
    /* 004 */ u8 syncAcks;
    /* 005 */ u8 randomSeed;  /* 80h valid | 7 bits */
    /* 006 */ u8 character;  /* read as unsigned; ff none */
    /* 007 */ u8 trackVote;
    /* 008 */ u8 unk_8;  /* 3 after reset */
    /* 009 */ u8 unk_9_0 : 2;  /* pair of ScriptNet_unk_02050818 and 020508bc, unused */
    /* 009 */ u8 unk_9_2 : 1;
    /* 009 */ u8 mode : 5;  /* chosen or voted game mode */
    /* 00a */ u8 isReady : 1;
    /* 00a */ u8 unk_a_1 : 1;
    /* 00a */ u8 hasVoted : 1;
    /* 00a */ u8 isCharacterLocked : 1;
    /* 00a */ u8 unk_a_4 : 1;
    /* 00a */ u8 unk_a_5 : 1;
    /* 00a */ u8 leader : 2;
    /* 00b */ u8 unk_b[3];  /* filled with the owned track bits, no reader is called; probably meant for racers */
    /* 00e */ u8 ownedTracks[3];  /* 24 bits, shop index */
    /* 011 */ u8 pad_11[0x3];
    /* 014 */ u32 wins;
};

typedef void *(*WFSiHeapAlloc)(void *heapArg, u32 size, void *ptr);

struct WFSiWork {
    /* 000 */ u32 status;  /* 0 stopped, 1 initialised, 2 ready */
    /* 004 */ void (*stateCallback)(void *arg);
    /* 008 */ u32 isInitialized : 1;
    /* 008 */ u32 isStarted : 1;
    /* 008 */ u32 hasContext : 1;
    /* 008 */ u32 isConnected : 1;
    /* 008 */ u32 isSending : 1;
    /* 008 */ u32 unk_08_5 : 1;
    /* 00c */ MIAllocator allocator;  /* symbol data_0211786c */
    /* 018 */ WFSiHeapAlloc heapAlloc;
    /* 01c */ void *heapArg;
    /* 020 */ void (*eventHandler)(void *context, u32 event, void *arg);
    /* 024 */ void *context;  /* allocated block, e2ch for the parent */
    /* 028 */ WFSParentContext *parent;
    /* 02c */ WFSChildContext *child;  /* a80 bytes allocated */
    /* 030 */ u8 unk_30[0xc];
    /* 03c */ u32 port;
    /* 040 */ u8 sendBuffer[0x400];
    /* 440 */ WMStatus wmStatus;  /* symbol data_02117ca0; +474/+476 maximum sizes for parent/child, +520 own MAC (data_02117d80) */
};

struct UnkEnt_0204a4f4 { u32 f0; u32 f4; void *f8; };

struct UnkStruct_0204a4f4 {
    u8 pad[0x91c];
    s32 f91c;
    UnkEnt_0204a4f4 ents[4];
};

struct UnkEnt_0204a2fc { u32 f0; u32 f4; void *f8; };

struct UnkStruct_0204a2fc {
    u8 pad[0x79c];
    u8 arr0[0x10][0xc];
    u8 arr1[0x10][0xc];
    u8 pad91c[4];
    UnkEnt_0204a2fc ents[4];
};

#ifdef __cplusplus
extern "C" {
#endif

void FrontEnd_OnNetMessage(void *o, FriendKeyMessage *m);
void FrontEnd_OnPlayerDataReceived(u8 *p0, u8 *p1);
FrontEnd *FrontEnd_ctor(FrontEnd *o);
void FrontEndEvent_ctor(u8 *p0);
s32 FrontEndEvent_dtor(s32 p0);
UnkStruct_0204a2fc *FrontEnd_dtor(UnkStruct_0204a2fc *o);
void FrontEnd_UpdateNetwork(void *o);
void FrontEnd_UpdateNetGames(FrontEnd *o);
s32 FrontEnd_GetHostGameInfo(u8 *p0, s32 p1);
s32 FrontEnd_GetHostId(u8 *p0, s32 p1);
s32 FrontEnd_IsHostEntryClosed(u8 *p0, s32 p1);
void FrontEnd_ConnectToHost(UnkStruct_0204a4f4 *o, s32 x);
s32 FrontEnd_IsLocalPlayerJoined(void);
void FrontEnd_SetSyncState(s32 p0, s32 p1);
s32 FrontEnd_GetSyncState(s32 p0);
s32 FrontEnd_GetPlayerSyncState(s32 p0, s32 p1);
s32 FrontEnd_IsSynced(s32 p0);
BOOL FrontEnd_HaveOthersReachedSyncState(FrontEnd *o);
void FrontEnd_UpdateHostGameInfo(FrontEnd *o);
void FrontEnd_UpdateHostList(FrontEnd *o);
void FrontEnd_UpdateSync(FrontEnd *o);
void FrontEnd_DeliverEvents(FrontEnd *o);
void FrontEnd_ResetPlayers(FrontEnd *o);
u32 FrontEnd_GetPlayerData(FrontEnd *o, u32 i, u32 j);
void FrontEnd_SetClearEvents(s32 p0, s32 p1);
s32 FrontEnd_ShouldClearEvents(s32 p0);
void FrontEnd_ClearEvents(FrontEnd *o);
s32 FrontEnd_PostEvent(s32 p0, s32 p1, s32 p2);
BOOL FrontEnd_GetEvents(FrontEnd *o, ScriptVariant *out);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MENU_FRONTEND_H */
