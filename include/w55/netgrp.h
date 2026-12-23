#ifndef W55_NETGRP_H
#define W55_NETGRP_H
/* w55: group/session object (members bitmask at 0xd0, current channel at 0xd5). */
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u8 blk[3][0x40];
    u8 c0;
    u8 c1;
} UnkStruct_netgrp_obj;

typedef struct {
    u8 pad0[4];
    u32 q;
    UnkStruct_netgrp_obj *tab[4];
    u8 f18[0x40];
    u8 f58[0x18];
    u8 e70[4][0x18];
    u32 members;
    u8 active;
    u8 ch;
    u8 pad_d6[0x3d8 - 0xd6];
    u32 arr3d8[4];
    u32 f3e8;
    u8 f3ec;
    u8 pad_3ed[3];
    u32 f3f0;
    u8 pad_3f4[4];
    u32 f3f8;
} UnkStruct_netgrp;

void MI_CpuFill8(void *dst, u8 val, u32 n);
void MIi_CpuCopy16(const void *src, void *dst, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
u8 *NetEventQueue_New(u32 q, s32 type, s32 size);
void NetEventQueue_Push(u32 q, u8 *m);
void NetInfoRequests_ClearPlayer(u32 a, u32 idx);

#ifdef __cplusplus
}
#endif
#endif
