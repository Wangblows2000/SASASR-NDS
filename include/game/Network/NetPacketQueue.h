#ifndef GAME_NETWORK_NETPACKETQUEUE_H
#define GAME_NETWORK_NETPACKETQUEUE_H

#include <nitro/types.h>
#include "base.h"
#include "game/Network/WfcLink.h"

typedef struct NetPacketHeader NetPacketHeader;
typedef struct NetPacketInfoRequest NetPacketInfoRequest;
typedef struct NetPacketName NetPacketName;
typedef struct NetPacketPlayerData NetPacketPlayerData;
typedef struct NetPacketQueue NetPacketQueue;
typedef struct NetPacketState NetPacketState;

typedef enum NetPacketType {
    NET_PACKET_MESSAGE = 55,
    NET_PACKET_PLAYER_DATA = 56,
    NET_PACKET_PLAYER_LIST = 57,
    NET_PACKET_PING = 58,
    NET_PACKET_PONG = 59,
    NET_PACKET_STATE = 60,
    NET_PACKET_NAME = 61,
    NET_PACKET_FRIEND_DATA = 62,
    NET_PACKET_INFO_REQUEST = 63
} NetPacketType;

struct NetPacketInfoRequest {
    /* 000 */ NetPacketHeader header;
    /* 004 */ u32 bits;
};

struct NetPacketName {
    /* 000 */ NetPacketHeader header;
    /* 004 */ u16 name[12];
};

struct NetPacketPlayerData {
    /* 000 */ NetPacketHeader header;
    /* 004 */ u8 data[0x40];
};

struct NetPacketQueue {
    /* 000 */ u32 size;  /* 2000 */
    /* 004 */ u32 overflowSize;  /* 200 more bytes behind the ring, holds the wrapped part again */
    /* 008 */ u32 writePos;
    /* 00c */ u32 readPos;
    /* 010 */ u32 used;  /* bytes, packets are rounded up to 4 */
    /* 014 */ u8 *buffer;
    /* 018 */ u8 canOverwrite;  /* drop the oldest packets when full; 1 here */
    /* 019 */ u8 pad_19[3];
};

struct NetPacketState {
    /* 000 */ NetPacketHeader header;
    /* 004 */ u32 state;
};

#ifdef __cplusplus
extern "C" {
#endif

void NetPacketQueue_Init(NetPacketQueue *p, u32 a, u32 b, u32 c, u8 d);
BOOL NetPacketQueue_Push(NetPacketQueue *rb, u8 *src);
s32 NetPacketQueue_Peek(u8 *p0);
void NetPacketQueue_Pop(NetPacketQueue *r);
void NetPacketQueue_Clear(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_NETWORK_NETPACKETQUEUE_H */
