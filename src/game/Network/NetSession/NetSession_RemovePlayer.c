#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 a[3][0x40];
    u8 c0;
    u8 c1;
} UnkStruct_02042138_sub;

u8 *NetEventQueue_New(u32 a, s32 b, s32 c);
void NetEventQueue_Push(u32 a, u8 *m);
void NetInfoRequests_ClearPlayer(u32 a, u32 idx);

static inline BOOL isActive(UnkStruct_02042138_sub *p, u32 idx)
{
    if (idx >= 4) {
        return FALSE;
    }
    return p->c1;
}

void NetSession_RemovePlayer(u8 *o, u32 idx)
{
    UnkStruct_02042138_sub *p = ((UnkStruct_02042138_sub **)(o + 8))[idx];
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

#pragma thumb reset
