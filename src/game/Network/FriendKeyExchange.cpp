// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Network/FriendKeyExchange.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Network/NetManager.h"
#include "libs/DWC/base/dwc_account.h"
#include "libs/DWC/friend/dwc_friend.h"
#include "libs/NitroSDK/mi/mi_memory.h"

typedef struct UnkEnt_02041460 UnkEnt_02041460;
typedef struct UnkMgr_02041460 UnkMgr_02041460;
typedef struct UnkMgr_020414d4 UnkMgr_020414d4;

struct UnkMgr_020414d4 {
    u8 pad0[0xd5];
    u8 fd5;
    u8 padd6[0x2a];
    u32 f100[4];
};

struct UnkEnt_02041460 {
    u32 a;
    u32 b;
    u8 pad8[8];
    u32 v;
};

struct UnkMgr_02041460 {
    u8 pad0[0x100];
    u32 f100[4];
};

#pragma thumb on

static inline void SetSlot(u32 i, u32 v) {
    UnkMgr_02041460 *m = (UnkMgr_02041460 *)NetManager_GetSession((u8 *)(*(void * *)data_027e018c));
    if (i < 4) {
        m->f100[i] = v;
    }
}

void FriendKeyExchange_ProcessReceived(FriendKeyExchange *p) {
    u32 mask;
    u32 i;
    if (p->roster != NULL && NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) == 3) {
        mask = p->receivedMask & p->pendingMask;
        if (mask != 0) {
            for (i = 0; i < 4; i++) {
                u32 bit = 1 << i;
                if (mask & bit) {
                    DWCFriendData tmp;
                    UnkEnt_02041460 *e = (UnkEnt_02041460 *)((u8 *)p + i * 8);
                    DWC_CreateFriendKeyToken((s32)&tmp, e->a, e->b);
                    SetSlot(i, e->v);
                    p->pendingMask &= ~bit;
                }
            }
        }
    }
}

static inline void SetSlot_FriendKeyExchange_OnMessage(u32 i, u32 v) {
    UnkMgr_020414d4 *m = ((UnkMgr_020414d4 * (*)(void *))NetManager_GetSession)((*(void * *)data_027e018c));
    if (i < 4) {
        m->f100[i] = v;
    }
}

/* The original reads the word 0x10 past the 8-byte key (past the frame),
 * the same offset FriendKeyExchange_ProcessReceived uses on the table entries. */
void FriendKeyExchange_OnMessage(UnkStruct_020414d4 *p, const FriendKeyMessage *msg) {
    if (msg->type == 4 && p->f28 != NULL) {
        if (msg->destinationMask & (1 << ((UnkMgr_020414d4 * (*)(void *))NetManager_GetSession)((*(void * *)data_027e018c))->fd5)) {
            UnkPair_020414d4 key;
            UnkPair_020414d4 *kp = &key;
            MI_CpuCopy8(msg->key, kp, sizeof(key));
            if (((BOOL (*)(void *, u64))DWC_CheckFriendKey)(((void *(*)(UnkIf_020414d4 *))p->f28->vt[3])(p->f28), key)) {
                p->tab[msg->sender] = *kp;
                SetSlot_FriendKeyExchange_OnMessage(msg->sender, ((u32 *)&key)[4]);
                p->f20 |= 1 << msg->sender;
                FriendKeyExchange_ProcessReceived((FriendKeyExchange *)p);
            }
        }
    }
}

struct UnkObj_02041564 {
    virtual void v0(); virtual void v1();
    virtual void v2(void *buf, s32 n, void *p);
};

extern "C" {

void FriendKeyExchange_OnFriendData(u8 *o, NetFriendDataEvent *m)
{
    if (m->type == 8) {
        u8 idx = m->player;
        u8 buf[12];
        MI_CpuCopy8(m->friendData, buf, 12);
        (*(UnkObj_02041564 **)(o + 0x28))->v2(buf, 1, ((u8 * (*)(u32))NetManager_GetSession)((*(u32 *)data_027e018c)) + 0x70 + idx * 0x18);
    }
}

}

#pragma thumb reset

