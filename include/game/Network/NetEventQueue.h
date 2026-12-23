#ifndef GAME_NETWORK_NETEVENTQUEUE_H
#define GAME_NETWORK_NETEVENTQUEUE_H

#include <nitro/types.h>
#include "base.h"

typedef struct NetEvent NetEvent;
typedef struct NetEventQueue NetEventQueue;
typedef struct NetHeap NetHeap;

typedef enum NetEventType {
    NET_EVENT_WIRELESS_UNAVAILABLE = 0,
    NET_EVENT_CONNECTED_TO_INTERNET = 1,
    NET_EVENT_RANKINGS_READY = 2,
    NET_EVENT_RANKINGS_CLOSED = 3,
    NET_EVENT_INVALID_USER_NAME = 4,
    NET_EVENT_REJECTED_BY_SERVER = 5,
    NET_EVENT_CONNECTED_AS = 6,
    NET_EVENT_CONNECTED_TO = 7,
    NET_EVENT_FRIEND_DATA = 8,
    NET_EVENT_INFO_REQUEST = 9,
    NET_EVENT_DISCONNECTED_SELF = 10,
    NET_EVENT_DISCONNECTED = 11,
    NET_EVENT_FRIEND_LIST_UPDATED = 12,
    NET_EVENT_WFC_ERROR = 13,
    NET_EVENT_WIRELESS_ERROR = 15
} NetEventType;

struct NetEvent {
    /* 000 */ struct NetEvent *next;
    /* 004 */ struct NetEvent *prev;
    /* 008 */ s32 type;  /* NetEventType, also the tag of the heap block */
    /* 00c */ u8 data[1];
};

struct NetEventQueue {
    /* 000 */ NetEvent *head;  /* oldest */
    /* 004 */ NetEvent *tail;
    /* 008 */ NetHeap *heap;
};

typedef void (*NetEventFunc)(void *context, NetEvent *event);

#ifdef __cplusplus
extern "C" {
#endif

void NetEventQueue_SetHeap(u8 *p0, s32 p1);
void NetEventQueue_New(u8 *p0, s32 p1, s32 p2);
void NetEventQueue_PushSimple(u8 *p0, s32 p1);
void NetEventQueue_Push(u8 *p0, u8 *p1);
s32 NetEventQueue_Peek(u8 *p0);
void NetEventQueue_Remove(u8 *p0, u8 *p1);

#ifdef __cplusplus
}
#endif

#endif /* GAME_NETWORK_NETEVENTQUEUE_H */
