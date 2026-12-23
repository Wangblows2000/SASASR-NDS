#ifndef LIBS_DWC_MAIN_DWC_MAIN_H
#define LIBS_DWC_MAIN_DWC_MAIN_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/friend/dwc_friend.h"
#include "libs/DWC/match/dwc_match.h"
#include "libs/GameSpy/gp/types.h"
#include "libs/GameSpy/gt2/gt2Socket.h"
#include "libs/GameSpy/types.h"

typedef struct DWCMain DWCMain;
typedef struct DWCMatchControl DWCMatchControl;
typedef struct DWCUserData DWCUserData;
typedef struct GT2ConnectionCallbacks GT2ConnectionCallbacks;
typedef struct UnkObj_02090e44 UnkObj_02090e44;

typedef void (*DWCLoginCallback)(int error, int profileId, void *param);

typedef void (*DWCConnectionClosedCallback)(int error, BOOL isLocal, BOOL isServer, u8 aid, int index, void *param);

struct DWCMain {
    /* 000 */ GT2Socket gt2Socket;
    /* 004 */ GT2ConnectionCallbacks gt2Callbacks;
    /* 014 */ int gt2SendBufSize;  /* default 2000 */
    /* 018 */ int gt2RecvBufSize;  /* default 2000 */
    /* 01c */ GPConnection gpConnection;  /* 0 = not initialised */
    /* 020 */ struct DWCUserData *userData;
    /* 024 */ int state;  /* DWCState */
    /* 028 */ int lastState;
    /* 02c */ u8 unk_2c;
    /* 02d */ u8 isClosingAll;  /* set while DWC_CloseAllConnectionsHard removes nodes */
    /* 02e */ u8 pad_2e[2];
    /* 030 */ u16 playerName[26];  /* at most 25 characters and 0 */
    /* 064 */ int profileId;  /* own, set by the login */
    /* 068 */ const char *gameName;  /* gcd_gamename */
    /* 06c */ const char *secretKey;  /* gcd_secret_key */
    /* 070 */ DWCLoginCallback loginCallback;
    /* 074 */ void *loginParam;
    /* 078 */ DWCUpdateServersCallback updateServersCallback;
    /* 07c */ void *updateServersParam;
    /* 080 */ DWCMatchedSCCallback matchedCallback;
    /* 084 */ void *matchedParam;
    /* 088 */ DWCConnectionClosedCallback closedCallback;
    /* 08c */ void *closedParam;
    /* 090 */ u8 loginControl[0x260];  /* static 02120450, seg39; read here: +4 state (94), +8 product id (98) */
    /* 2f0 */ u8 friendControl[0x60];  /* static 0212043c + c, seg39 */
    /* 350 */ struct DWCMatchControl matchControl;  /* size 7d8, defined below */
    /* b28 */ u8 transportControl[0x728];  /* static 02120d5c, seg41 */
};

struct UnkObj_02090e44 {
    u8 pad[0x24];
    u32 f24;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210ebc8[];
extern u8 data_0210ebcc[];
extern char data_0210ebd0[];
extern char data_0210ebd8[];
extern u8 sWork_dwc_main[];
extern u8 sAidList_dwc_main[];
extern u8 sConnections_dwc_main[];
extern u8 sConnectionRecords_dwc_main[];
extern char gcd_secret_key[];

void DWC_InitFriendsMatch(UnkObj_02090e44 *obj, u32 a1, char *name, u32 sz1, u32 sz2, u32 a5, u32 a6);
void DWC_ShutdownFriendsMatch(void);
void DWC_ProcessFriendsMatch(void);
BOOL DWC_LoginAsync(const u16 *name, u32 a1, u32 a2, u32 a3);
BOOL DWC_UpdateServersAsync(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2);
BOOL DWC_ConnectToAnybodyAsync(u32 a0, s32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3, u32 s4, u32 s5, u32 s6, u32 s7);
BOOL DWC_ConnectToFriendsAsync(u32 a0, u8 *list, s32 n, u8 b, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11, u32 a12);
BOOL DWC_SetupGameServer(u32 a0, s32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3, u32 s4);
BOOL DWC_ConnectToGameServerAsync(u32 a0, s32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3, u32 s4);
s32 DWC_SetConnectionClosedCallback(s32 p0, s32 p1);
s32 DWC_CloseAllConnectionsHard(void);
s32 DWC_CloseConnectionHard(s32 p0);
s32 DWC_GetNumConnectionHost(void);
u8 DWC_GetMyAID(void);
s32 DWC_GetAIDList(u8 **out);
s32 DWC_GetAIDBitmap(void);
s32 DWC_IsValidAID(s32 p0);
s32 DWC_GetState(void);
u8 DWC_GetServerAID(void);
s32 DWC_IsServerMyself(void);
s32 DWCi_GT2Startup(void);
void *DWCi_GetGT2ConnectionByAid(u32 id);
s32 DWCi_GetConnectionAid(void);
s32 DWCi_GetFreeConnectionIndex(void);
void DWCi_InitConnectionList(void);
s32 DWCi_GetConnectionEntry(s32 p0);
void *DWCi_GetConnectionEntryByProfileId(s32 v);
s32 DWCi_GetConnectionRecord(s32 p0);
BOOL DWCi_IsAidConnected(u32 id);
void DWCi_ChangeState(s32 p0);
s32 DWCi_DeleteNodeByAid(s32 p0);
u32 DWCi_AidListToBitmap(const u8 *p, s32 n);
s32 DWCi_HandleGPError_dwc_main(s32 res);
s32 DWCi_HandleGT2Error_dwc_main(s32 res);
s32 DWCi_CloseConnectionHardByAid(u32 id);
void DWCi_LoginCallback(s32 p0, s32 p1);
void DWCi_UpdateServersCallback(s32 p0, s32 p1);
void DWCi_MatchedCallback(s32 a, s32 b, s32 c, s32 d, s32 e);
void DWCi_GPErrorCallback(s32 p0, u8 *p1);
void DWCi_GPRecvBuddyMessageCallback(u32 a0, u32 *a1);
void DWCi_GT2ReceivedCallback_dwc_main(s32 p0, s32 p1, s32 p2, s32 p3);
void DWCi_ProcessConnectionClosed(u32 a0, s32 kind, BOOL flag, u8 idx);
void DWCi_GT2ClosedCallback(s32 p0, s32 p1);
void DWCi_GT2PingCallback_dwc_main(void);
void DWCi_GT2SocketErrorCallback(void);
void DWCi_SetMatchType(s32 p0);
s32 DWCi_GetServerAid(void);
BOOL DWCi_IsNodeListValid(void);

#ifdef __cplusplus
}
#endif

#ifdef PLATFORM_DC
/* No network on the Dreamcast, see dwc_account.h. */
static inline s32 DcNoWfc_DWC_GetNumConnectionHost(void) { return 0; }
#define DWC_GetNumConnectionHost DcNoWfc_DWC_GetNumConnectionHost
#endif

#endif /* LIBS_DWC_MAIN_DWC_MAIN_H */
