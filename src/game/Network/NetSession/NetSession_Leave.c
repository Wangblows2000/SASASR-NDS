#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 a[3][0x40];
    u8 c0;
    u8 c1;
} UnkStruct_020421b8_sub;

u8 *NetEventQueue_New(u32 a, s32 b, s32 c);
void NetEventQueue_Push(u32 a, u8 *m);
void NetInfoRequests_ClearPlayer(u32 a, u32 idx);

static inline BOOL isActive(UnkStruct_020421b8_sub *p, u32 idx)
{
    if (idx >= 4) {
        return FALSE;
    }
    return p->c1;
}

static inline void deact(u8 *o, u32 idx)
{
    UnkStruct_020421b8_sub *p = ((UnkStruct_020421b8_sub **)(o + 8))[idx];
    u8 *m;
    if (isActive(p, idx)) {
        p->c1 = 0;
        *(u32 *)(o + 0xd0) &= ~(1 << idx);
        if (idx == o[0xd5]) {
            o[0xd4] = 0;
            o[0xd5] = 0;
            m = NetEventQueue_New(*(u32 *)(o + 4), 10, 0);
        } else {
            m = NetEventQueue_New(*(u32 *)(o + 4), 11, 1);
            m[0xc] = idx;
        }
        NetEventQueue_Push(*(u32 *)(o + 4), m);
        NetInfoRequests_ClearPlayer(*(u32 *)(o + 0x3f8), idx);
    }
}

void NetSession_Leave(u8 *o)
{
    if (o[0xd4] != 0) {
        deact(o, o[0xd5]);
    }
}

#pragma thumb reset
