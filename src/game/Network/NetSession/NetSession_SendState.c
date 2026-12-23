#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 type : 8;
    u32 ch : 4;
    u32 mask : 4;
    u32 kind : 16;
    u32 val;
} UnkMsg_02041e74;

typedef struct {
    u8 pad0[0xd0];
    u32 members;
    u8 pad_d4;
    u8 ch;
    u8 pad_d6[0x3e8 - 0xd6];
    u32 f3e8;
    u8 f3ec;
    u8 pad_3ed[3];
    u32 f3f0;
} UnkStruct_02041e74;

extern void *data_027e018c;
void NetManager_SendPacket(void *mgr, UnkMsg_02041e74 *msg, s32 a, s32 b);

void NetSession_SendState(UnkStruct_02041e74 *p) {
    u32 o = p->f3f0;
    u32 m = p->members & ~(1 << p->ch);
    u8 ch;
    o &= m;
    p->f3f0 = o;
    ch = p->ch;
    if (p->f3ec) {
        UnkMsg_02041e74 a;
        p->f3ec = 0;
        a.type = 0x3c;
        a.kind = 8;
        a.ch = ch;
        a.mask = m;
        if (a.mask) {
            a.val = p->f3e8;
            NetManager_SendPacket(data_027e018c, &a, 1, -1);
            p->f3f0 = a.mask;
        }
    } else {
        m &= ~p->f3f0;
        if (m) {
            UnkMsg_02041e74 b;
            b.type = 0x3c;
            b.kind = 8;
            b.ch = ch;
            b.mask = m;
            if (b.mask) {
                b.val = p->f3e8;
                NetManager_SendPacket(data_027e018c, &b, 1, -1);
                p->f3f0 |= b.mask;
            }
        }
    }
}

#pragma thumb reset
