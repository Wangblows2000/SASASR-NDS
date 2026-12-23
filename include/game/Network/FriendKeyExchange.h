#ifndef GAME_NETWORK_FRIENDKEYEXCHANGE_H
#define GAME_NETWORK_FRIENDKEYEXCHANGE_H

#include <nitro/types.h>
#include "base.h"
#include "game/Network/WfcLink.h"

typedef struct FriendKeyExchange FriendKeyExchange;
typedef struct FriendKeyMessage FriendKeyMessage;
typedef struct FriendRosterAdapter FriendRosterAdapter;
typedef struct NetEvent NetEvent;
typedef struct NetFriendDataEvent NetFriendDataEvent;
typedef struct NetPacketHeader NetPacketHeader;
typedef struct UnkIf_020414d4 UnkIf_020414d4;
typedef struct UnkStruct_020414d4 UnkStruct_020414d4;

struct FriendKeyExchange {
    /* 000 */ u64 keys[4];  /* DWC friend key per player */
    /* 020 */ u32 receivedMask;
    /* 024 */ u32 pendingMask;  /* tentative; tested and cleared, no code that sets it was found */
    /* 028 */ FriendRosterAdapter *roster;  /* set by the script function Script_AttachFriendRoster to GameData+1488 */
};

struct FriendKeyMessage {
    /* 000 */ NetPacketHeader header;
    /* 004 */ u8 type;
    /* 005 */ u8 sender;
    /* 006 */ u8 destinationMask;
    /* 007 */ u8 key[8];
};

struct NetFriendDataEvent {
    /* 000 */ NetEvent *next;
    /* 004 */ NetEvent *prev;
    /* 008 */ s32 type;
    /* 00c */ u8 player;
    /* 00d */ u8 friendData[12];
};

typedef u64 UnkPair_020414d4;

struct UnkIf_020414d4 {
    void **vt;
};

struct UnkStruct_020414d4 {
    UnkPair_020414d4 tab[4];
    u32 f20;
    u32 f24;
    UnkIf_020414d4 *f28;
};

#ifdef __cplusplus
extern "C" {
#endif

void FriendKeyExchange_ProcessReceived(FriendKeyExchange *p);
void FriendKeyExchange_OnMessage(UnkStruct_020414d4 *p, const FriendKeyMessage *msg);
void FriendKeyExchange_OnFriendData(u8 *o, NetFriendDataEvent *m);

#ifdef __cplusplus
}
#endif

#endif /* GAME_NETWORK_FRIENDKEYEXCHANGE_H */
