#ifndef GAME_NETWORK_NETINFOREQUESTS_H
#define GAME_NETWORK_NETINFOREQUESTS_H

#include <nitro/types.h>
#include "base.h"

typedef struct NetInfoRequests NetInfoRequests;

typedef enum NetInfoBit {
    NET_INFO_NAME = 1,
    NET_INFO_FRIEND_DATA = 2
} NetInfoBit;

struct NetInfoRequests {
    /* 000 */ u32 bits[4];  /* NetInfoBit per player */
    /* 010 */ u32 count;  /* number of set bits over all players */
    /* 014 */ u32 current;  /* player that was asked last */
    /* 018 */ u32 ticks;  /* a request is sent every 4 updates */
};

#ifdef __cplusplus
extern "C" {
#endif

void NetInfoRequests_ctor(u8 *p0);
void NetInfoRequests_ClearPlayer(u32 *o, u32 idx);
void NetInfoRequests_Add(u32 *o, u32 idx, u32 bits);
void NetInfoRequests_Remove(u32 *o, u32 idx, u32 bits);
s32 NetInfoRequests_Has(s32 p0, s32 p1, s32 p2);
void NetInfoRequests_Update(NetInfoRequests *o);

#ifdef __cplusplus
}
#endif

#endif /* GAME_NETWORK_NETINFOREQUESTS_H */
