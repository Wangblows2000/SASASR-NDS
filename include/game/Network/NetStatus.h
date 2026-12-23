#ifndef GAME_NETWORK_NETSTATUS_H
#define GAME_NETWORK_NETSTATUS_H

#include <nitro/types.h>
#include "base.h"

typedef struct NetStatus NetStatus;
typedef struct WfcConfig WfcConfig;

typedef enum NetStatusFlag {
    NET_FLAG_SELF_DISCONNECTED = 1,
    NET_FLAG_PLAYER_LEFT = 2,
    NET_FLAG_ALL_PLAYERS_LEFT = 4,
    NET_FLAG_WFC_ERROR = 8,
    NET_FLAG_WIRELESS_ERROR = 16
} NetStatusFlag;

typedef enum NetStatusState {
    NET_STATUS_NONE = 0,
    NET_STATUS_PLAYER_LEFT = 1,
    NET_STATUS_LAST_PLAYER_LEFT = 2,
    NET_STATUS_SELF_DISCONNECTED = 3,
    NET_STATUS_WFC_ERROR = 4,
    NET_STATUS_WIRELESS_ERROR = 5
} NetStatusState;

struct NetStatus {
    /* 000 */ vu8 isMatchError;  /* tentative; set for codes of peer communication */
    /* 001 */ vu8 leftPlayerMask;  /* 1 << player, or-ed at event 11; never read */
    /* 002 */ vu8 ignoreDisconnects;  /* events 10 and 11 are skipped */
    /* 003 */ vu8 leftPlayer;  /* number of the last player that left */
    /* 004 */ vu32 errorType;  /* DWCErrorType */
    /* 008 */ vu32 time;  /* vblank count of the last event */
    /* 00c */ vu32 flags;  /* NetStatusFlag */
    /* 010 */ vu32 state;  /* NetStatusState */
    /* 014 */ s32 errorCode;  /* positive WFC code; -1 = no code */
    /* 018 */ u32 errorTextKey;  /* StringKey of the text */
};

struct WfcConfig {
    /* 000 */ void *userData;  /* DWCUserData, GameData+26c */
    /* 004 */ void *friends;  /* DWCFriendData[64], GameData+2ac */
    /* 008 */ s32 friendCount;  /* 40 */
    /* 00c */ void *records;  /* GameData+5cc */
    /* 010 */ s32 recordSize;  /* 14 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern NetStatus sNetStatus;

void NetStatus_Reset(void);
s32 NetStatus_HasRecentDisconnect(s32 p0);
s32 NetStatus_GetFlags(void);
s32 NetStatus_GetLeftPlayer(void);
void NetStatus_OnEvent(void *unused, WfcConfig *m);
void NetStatus_SetIgnoreDisconnects(s32 p0);
void NetStatus_SetError(s32 id, s32 mode);
s32 NetStatus_GetErrorCode(void);
s32 NetStatus_GetErrorType(void);
s32 NetStatus_IsMatchError(void);
s32 NetStatus_GetErrorTextKey(void);
BOOL NetStatus_IsConnectionLostError(void);
void NetStatus_SetErrorText(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_NETWORK_NETSTATUS_H */
