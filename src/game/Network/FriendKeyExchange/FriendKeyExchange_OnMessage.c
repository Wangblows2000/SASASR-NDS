#include <nitro/types.h>

#pragma thumb on

typedef u64 UnkPair_020414d4;

typedef struct UnkIf_020414d4 {
    void **vt;
} UnkIf_020414d4;

typedef struct {
    UnkPair_020414d4 tab[4];
    u32 f20;
    u32 f24;
    UnkIf_020414d4 *f28;
} UnkStruct_020414d4;

typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7[8];
} UnkMsg_020414d4;

typedef struct {
    u8 pad0[0xd5];
    u8 fd5;
    u8 padd6[0x2a];
    u32 f100[4];
} UnkMgr_020414d4;

extern void *data_027e018c;

UnkMgr_020414d4 *NetManager_GetSession(void *);
void MI_CpuCopy8(const void *, void *, u32);
BOOL DWC_CheckFriendKey(void *, u64);
void FriendKeyExchange_ProcessReceived(UnkStruct_020414d4 *);

static inline void SetSlot(u32 i, u32 v) {
    UnkMgr_020414d4 *m = NetManager_GetSession(data_027e018c);
    if (i < 4) {
        m->f100[i] = v;
    }
}

/* The original reads the word 0x10 past the 8-byte key (past the frame),
 * the same offset FriendKeyExchange_ProcessReceived uses on the table entries. */
void FriendKeyExchange_OnMessage(UnkStruct_020414d4 *p, const UnkMsg_020414d4 *msg) {
    if (msg->f4 == 4 && p->f28 != NULL) {
        if (msg->f6 & (1 << NetManager_GetSession(data_027e018c)->fd5)) {
            UnkPair_020414d4 key;
            UnkPair_020414d4 *kp = &key;
            MI_CpuCopy8(msg->f7, kp, sizeof(key));
            if (DWC_CheckFriendKey(((void *(*)(UnkIf_020414d4 *))p->f28->vt[3])(p->f28), key)) {
                p->tab[msg->f5] = *kp;
                SetSlot(msg->f5, ((u32 *)&key)[4]);
                p->f20 |= 1 << msg->f5;
                FriendKeyExchange_ProcessReceived(p);
            }
        }
    }
}

#pragma thumb reset
