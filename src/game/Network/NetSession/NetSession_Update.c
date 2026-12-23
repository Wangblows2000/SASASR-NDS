#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 a[3][0x40];
    u8 c0;
    u8 c1;
} UnkStruct_020418cc_sub;

void NetSession_ProcessPackets(u8 *o);
void NetSession_SendState(u8 *o);
void NetInfoRequests_Update(u32 x);
void MI_CpuCopy8(const void *src, void *dst, u32 n);

void NetSession_Update(u8 *o)
{
    UnkStruct_020418cc_sub *p;
    NetSession_ProcessPackets(o);
    p = ((UnkStruct_020418cc_sub **)(o + 8))[o[0xd5]];
    if (o[0xd4] != 0) {
        MI_CpuCopy8(p->a[2], p->a[1 - p->c0], 0x40);
        p->c0 = 1 - p->c0;
    }
    NetSession_SendState(o);
    NetInfoRequests_Update(*(u32 *)(o + 0x3f8));
}

#pragma thumb reset
