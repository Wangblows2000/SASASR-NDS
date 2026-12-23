// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
// bss: 0x02117830-0x02117834
#include <nitro/types.h>
#include "game/Network/NetSession.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Network/NetLink.h"
#include "game/Network/NetManager.h"
#include "game/Network/WfcLink.h"
#include "game/Network/WfsShare.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/NitroSDK/mi/mi_memory.h"

typedef struct UnkMsgB_02042434 UnkMsgB_02042434;

struct UnkMsgB_02042434 {
    NetPacketHeader hdr;
    u8 data[0x40];
};

struct UnkConn_02042434 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void send(void *msg, s32 flag);
};

#pragma thumb on

void NetSession_SendUpdate(NetSession *o, UnkConn_02042434 *c)
{
    static u32 wait;
    UnkMsgB_02042434 msg2;
    UnkMsgB_02042434 msg3;
    UnkMsgB_02042434 msg4;
    NetPacketPing msg1;
    u32 ch;
    u32 k;
    u32 others;
    u32 bit;
    NetPlayerSlot *s;
    NetPacketHeader *h;

    ch = o->localPlayer;
    if (!o->isJoined) {
        return;
    }
    if (o->pingDelay != 0) {
        o->pingDelay--;
    } else {
        others = o->playerMask & ~(1 << ch);
        if (others) {
            o->pingDelay = 0x1e;
            for (k = 0; k < 4; k++) {
                if (++o->pingTarget >= 4) {
                    o->pingTarget = 0;
                }
                if (others & (1 << o->pingTarget)) {
                    msg1.header.type = 0x3a;
                    msg1.header.size = 0xc;
                    msg1.header.sender = o->localPlayer;
                    msg1.header.destination = 1 << o->pingTarget;
                    o->pingNumbers[o->pingTarget]++;
                    msg1.number = o->pingNumbers[o->pingTarget];
                    msg1.sendTime = *(vu32 *)DSSHARED(0x02fffc3c);
                    c->send(&msg1, 0);
                    break;
                }
            }
        }
    }

    if (NetLink_GetType((s32)c) == 2) {
        if (o->dataDelay != 0) {
            o->dataDelay--;
        } else {
            h = &msg2.hdr;
            h->type = 0x38;
            h->size = 0x44;
            h->sender = ch;
            h->destination = 1;
            s = o->slots[ch];
            MI_CpuCopy8(s->data[s->current], h + 1, 0x40);
            c->send(h, 0);
        }
    }
    if (NetLink_GetType((s32)c) == 3) {
        u32 j; u32 ot; u32 m;
        ot = o->playerMask & ~(1 << o->localPlayer);
        if (!ot) {
            return;
        }
        for (j = 0; j < 4; j++) {
            if (++o->dataTarget >= 4) {
                o->dataTarget = 0;
            }
            m = 1 << o->dataTarget;
            if (ot & m) {
                break;
            }
        }
        if (o->dataDelay != 0) {
            o->dataDelay--;
        } else {
            h = &msg3.hdr;
            h->type = 0x38;
            h->size = 0x44;
            h->sender = ch;
            h->destination = m;
            s = o->slots[ch];
            MI_CpuCopy8(s->data[s->current], h + 1, 0x40);
            c->send(h, 0);
        }
    }
    if (NetLink_GetType((s32)c) == 1) {
        if (NetManager_GetWfsShare((u8 *)(*(u32 *)data_027e018c)) != 0) {
            if (((BOOL (*)(void *))WfsShare_GetBusyBitmap)((void *)NetManager_GetWfsShare((u8 *)(*(u32 *)data_027e018c)))) {
                wait = 8;
            }
            if (wait != 0) {
                wait--;
                return;
            }
        }
        others = o->playerMask & ~(1 << o->localPlayer);
        if (others) {
            for (k = 0; k < 4; k++) {
                if (k == 0 || ((1 << k) & others)) {
                    bit = ~(1 << k) & others;
                    if (bit) {
                        if (o->dataDelay != 0) {
                            o->dataDelay--;
                        } else {
                            h = &msg4.hdr;
                            h->type = 0x38;
                            h->size = 0x44;
                            h->sender = k;
                            h->destination = bit;
                            s = o->slots[k];
                            MI_CpuCopy8(s->data[s->current], h + 1, 0x40);
                            c->send(h, 0);
                        }
                    }
                }
            }
        }
    }
}

#pragma thumb reset
