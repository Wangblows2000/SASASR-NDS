#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 a;
    u32 b;
    u8 pad8[8];
    u32 v;
} UnkEnt_02041460;

typedef struct {
    u8 pad0[0x20];
    u32 f20;
    u32 f24;
    void *f28;
} UnkStruct_02041460;

typedef struct {
    u8 pad0[0x100];
    u32 f100[4];
} UnkMgr_02041460;

typedef struct {
    u32 w[3];
} UnkTmp_02041460;

extern void *data_027e018c;

s32 NetManager_GetLinkType(void *);
void DWC_CreateFriendKeyToken(UnkTmp_02041460 *, u32, u32);
UnkMgr_02041460 *NetManager_GetSession(void *);

static inline void SetSlot(u32 i, u32 v) {
    UnkMgr_02041460 *m = NetManager_GetSession(data_027e018c);
    if (i < 4) {
        m->f100[i] = v;
    }
}

void FriendKeyExchange_ProcessReceived(UnkStruct_02041460 *p) {
    u32 mask;
    u32 i;
    if (p->f28 != NULL && NetManager_GetLinkType(data_027e018c) == 3) {
        mask = p->f20 & p->f24;
        if (mask != 0) {
            for (i = 0; i < 4; i++) {
                u32 bit = 1 << i;
                if (mask & bit) {
                    UnkTmp_02041460 tmp;
                    UnkEnt_02041460 *e = (UnkEnt_02041460 *)((u8 *)p + i * 8);
                    DWC_CreateFriendKeyToken(&tmp, e->a, e->b);
                    SetSlot(i, e->v);
                    p->f24 &= ~bit;
                }
            }
        }
    }
}

#pragma thumb reset
