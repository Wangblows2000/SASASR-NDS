#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 id;
    u8 pad1[3];
    u8 *bufs[2];
} UnkChan_0204a880;

typedef struct {
    u8 pad0[0x790];
    u32 f790;
    u8 f794;
    u8 pad795[0x920 - 0x795];
    UnkChan_0204a880 ch[4];
} UnkStruct_0204a880;

extern void *data_027e018c;
void *NetManager_GetSession(void *);
u32 NetSession_GetLocalPlayer(void *);
u32 NetSession_GetPlayerMask(void *);
BOOL NetSession_IsPlayerActive(void *, u32);

static inline u8 *Slot_0204a880(UnkStruct_0204a880 *o, u32 i) {
    if (i < 4) {
        return o->ch[i].bufs[1];
    } else {
        return 0;
    }
}

static inline u32 Val_0204a880(UnkStruct_0204a880 *o, u32 i) {
    if (NetSession_IsPlayerActive(NetManager_GetSession(data_027e018c), i)) {
        return Slot_0204a880(o, i)[i] & 0x7f;
    } else {
        return 0;
    }
}

void FrontEnd_UpdateSync(UnkStruct_0204a880 *o) {
    u32 me = NetSession_GetLocalPlayer(NetManager_GetSession(data_027e018c));
    u32 v = Val_0204a880(o, me);
    BOOL same = TRUE;
    s32 cnt = 0;
    u8 *mine;
    u32 mask;
    u32 i;
    u32 t;

    for (i = 0; i < 4; i++) {
        if (i != me && NetSession_IsPlayerActive(NetManager_GetSession(data_027e018c), i)) {
            cnt++;
            if (v != Val_0204a880(o, i)) {
                same = FALSE;
                break;
            }
        }
    }
    mine = Slot_0204a880(o, me);
    mine[4] |= (u8)(((cnt != 0 && same) ? 1 : 0) << me);
    for (i = 0; i < 4; i++) {
        if (i != me && NetSession_IsPlayerActive(NetManager_GetSession(data_027e018c), i)) {
            u8 *s = Slot_0204a880(o, i);
            if (v == (s[i] & 0x7f) && ((s[4] >> i) & 1)) {
                mine[4] |= (u8)(1 << i);
            }
        }
    }
    mask = NetSession_GetPlayerMask(NetManager_GetSession(data_027e018c));
    for (i = 0; i < 4; i++) {
        if ((1 << i) & mask) {
            u8 *s = Slot_0204a880(o, i);
            if (v == (s[i] & 0x7f)) {
                o->f790 |= ((s[4] & mask) == mask ? 1 : 0) << i;
            }
        }
    }
    t = (o->f790 & mask) == mask ? 1 : 0;
    v |= t << 7;
    mine[me] = v;
    o->f794 = t;
    for (i = 0; i < 4; i++) {
        if (i != me && NetSession_IsPlayerActive(NetManager_GetSession(data_027e018c), i)) {
            u8 *s = Slot_0204a880(o, i);
            mine[i] = s[i];
            if (v != s[me]) {
                o->f794 = 0;
            }
        }
    }
}

#pragma thumb reset
