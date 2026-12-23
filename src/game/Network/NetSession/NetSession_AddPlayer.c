#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 a[3][0x40];
    u8 c0;
    u8 c1;
} UnkStruct_02041fb8_sub;

extern u32 data_027e018c;
void MI_CpuFill8(void *dst, s32 c, u32 n);
void MIi_CpuClear16(u32 v, void *dst, u32 n);
u8 *NetEventQueue_New(u32 a, s32 b, s32 c);
void NetEventQueue_Push(u32 a, u8 *m);
void NetInfoRequests_Add(u32 a, u32 idx, s32 c);
s32 NetManager_GetLinkType(u32 a);
s32 DWC_IsValidFriendData(void *p);

static inline void clr(UnkStruct_02041fb8_sub *p)
{
    u32 j;
    for (j = 0; j < 3; j++) {
        if (j != 2) {
            MI_CpuFill8(p->a[j], 0, 0x40);
        }
    }
    p->c0 = 0;
    p->c1 = 0;
}

void NetSession_AddPlayer(u8 *o, u32 idx)
{
    UnkStruct_02041fb8_sub *p = ((UnkStruct_02041fb8_sub **)(o + 8))[idx];
    u8 *m;
    clr(p);
    p->c1 = 1;
    *(u32 *)(o + 0xd0) |= 1 << idx;
    MIi_CpuClear16(0, o + 0x70 + idx * 0x18, 0x18);
    m = NetEventQueue_New(*(u32 *)(o + 4), 7, 1);
    m[0xc] = idx;
    NetEventQueue_Push(*(u32 *)(o + 4), m);
    NetInfoRequests_Add(*(u32 *)(o + 0x3f8), idx, 1);
    if (NetManager_GetLinkType(data_027e018c) == 1 || NetManager_GetLinkType(data_027e018c) == 2) {
        if (DWC_IsValidFriendData(o + 0x3fc)) {
            NetInfoRequests_Add(*(u32 *)(o + 0x3f8), idx, 2);
        }
    }
}

#pragma thumb reset
