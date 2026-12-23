#include <nitro/types.h>
#include "game/Network/NetInfoRequests.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetSession.h"
#include "game/Network/WfcLink.h"
#include "libs/NitroSDK/mi/mi_memory.h"

typedef struct UnkMsg_02042a94 UnkMsg_02042a94;
typedef struct UnkStruct_020431f4_NetManager_SendPacket UnkStruct_020431f4_NetManager_SendPacket;

struct UnkMsg_02042a94 {
    NetPacketHeader hdr;
    u32 a;
};

#pragma thumb on

void NetInfoRequests_ctor(u8 *p0) {
    MIi_CpuClear32(0, p0, 0x10);
    *(u32 *)((u8 *)p0 + 0x18) = 0;
    *(u32 *)((u8 *)p0 + 0x14) = 0;
    *(u32 *)((u8 *)p0 + 0x10) = 0;
}

static inline s32 popcnt(u32 x)
{
    s32 n = 0;
    while (x != 0) {
        n++;
        x &= x - 1;
    }
    return n;
}

void NetInfoRequests_ClearPlayer(u32 *o, u32 idx)
{
    o[4] -= popcnt(o[idx]);
    o[idx] = 0;
}

void NetInfoRequests_Add(u32 *o, u32 idx, u32 bits)
{
    o[4] += popcnt(bits & ~o[idx]);
    o[idx] |= bits;
}

void NetInfoRequests_Remove(u32 *o, u32 idx, u32 bits)
{
    o[4] -= popcnt(bits & o[idx]);
    o[idx] &= ~bits;
}

s32 NetInfoRequests_Has(s32 p0, s32 p1, s32 p2) {
    if ((*(u32 *)((u8 *)p0 + ((s32)p1 << 2)) & (s32)p2) != 0) {
        return 1;
    }
    return 0;
}

void NetInfoRequests_Update(NetInfoRequests *o)
{
    UnkMsg_02042a94 msg;
    u32 i;
    u32 mask;
    if (o->count != 0) {
        if (++o->ticks >= 4) {
            o->ticks = 0;
            for (i = 0; i < 4; i++) {
                if (++o->current == 4) {
                    o->current = 0;
                }
                mask = o->bits[o->current];
                if (mask != 0) {
                    break;
                }
            }
            if (mask != 0) {
                msg.hdr.type = 0x3f;
                msg.hdr.size = 8;
                msg.hdr.sender = NetSession_GetLocalPlayer(NetManager_GetSession((u8 *)(*(u32 *)data_027e018c)));
                msg.hdr.destination = 1 << o->current;
                msg.a = o->bits[o->current];
                NetManager_SendPacket((UnkStruct_020431f4_NetManager_SendPacket *)(*(u32 *)data_027e018c), (s32)&msg, 0, 0x32);
            }
        }
    }
}

#pragma thumb reset

