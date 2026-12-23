#ifndef GAME_NETWORK_NETHEAP_H
#define GAME_NETWORK_NETHEAP_H

#include <nitro/types.h>
#include "base.h"

typedef struct NetHeap NetHeap;

struct NetHeap {
    /* 000 */ void *memory;
    /* 004 */ void *expHeap;  /* NNSFndHeapHandle */
};

#ifdef __cplusplus
extern "C" {
#endif

s32 NetHeap_ctor(u8 *p0, s32 p1);
s32 NetHeap_Alloc(u8 *p0, s32 p1, s32 p2);
void *NetHeap_AllocAligned(NetHeap *heap, u32 size, s32 align, s32 tag);
void NetHeap_Free(u8 *p0, s32 p1);
s32 NetPacketHeap_ctor(u8 *p0, s32 p1, s32 p2);
s32 NetPacketHeap_dtor(u8 *p0);
s32 NetPacketHeap_Alloc(u8 *p0, s32 p1);
void NetPacketHeap_Free(u8 *p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* GAME_NETWORK_NETHEAP_H */
