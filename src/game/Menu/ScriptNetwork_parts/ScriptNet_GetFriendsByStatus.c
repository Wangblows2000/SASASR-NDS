#include <nitro/types.h>
#include "game/Menu/ScriptNetwork.h"
#include "engine/Script/ScriptVm.h"
#include "game/Network/NetManager.h"
#include "game/Network/WfcLink.h"
#include "game/Race/GameMode.h"
#include "game/Save/GameData.h"
#include "libs/DWC/base/dwc_account.h"

typedef struct UnkVal_02050b3c UnkVal_02050b3c;

struct UnkVal_02050b3c { s32 p; };

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on
/* the handle is built in a 4-byte temporary first; each use costs one dead stack slot */
static inline void VarInit(ScriptVariant *v, s32 a, u8 b) {
    UnkVal_02050b3c t;
    t.p = a;
    *(UnkVal_02050b3c *)&v->value = t;
    v->type = b;
    ((void (*)(UnkVal_02050b3c, u8))ScriptValue_AddRef)(*(UnkVal_02050b3c *)&v->value, b);
}

void ScriptNet_GetFriendsByStatus(void *unused, UnkArg_02050b3c *arg) {
    ScriptVariant v;
    ScriptVariant a1, b1, a2, b2;
    UnkPkt_02050b3c *pkt = arg->pkt;
    u32 count;
    u32 hi;
    u32 lo;
    s32 id;
    u32 i;

    hi = pkt->hi;
    count = pkt->start;
    if (count >= hi) {
        ScriptVariant_SetUlong(arg->f14, count);
        return;
    }
    lo = pkt->lo;
    id = pkt->id;
    VarInit(&v, pkt->val, arg->type[1]);
    ScriptArrayType_GetLength((s32)((u8 *)&gScriptArrayType), (u8 *)&v);
    ScriptVariant_dtor((s32)&v);
    for (i = 0; i < 0x40; i++) {
        if (!((BOOL (*)(void *))DWC_IsValidFriendData)((*(u8 * *)&gGameData) + 0x2ac + i * 0xc)) {
            continue;
        }
        if (NetManager_GetLinkType((*(void * *)data_027e018c)) == 3 && FriendRoster_IsFriendConfirmed((s32)((*(u8 * *)&gGameData) + 0x26c), i)) {
            if (NetManager_GetWfcLink((*(void * *)data_027e018c)) == 0) {
                continue;
            }
            if (id != WfcLink_GetFriendStatus(NetManager_GetWfcLink((*(void * *)data_027e018c)), i, 0)) {
                continue;
            }
            if (count >= lo && count < hi) {
                VarInit(&a1, arg->pkt->val, arg->type[1]);
                b1.type = 2;
                b1.value = i;
                ScriptArrayType_Append((s32)((u8 *)&gScriptArrayType), (u8 *)&a1, (s32)&b1);
                ScriptVariant_dtor((s32)&b1);
                ScriptVariant_dtor((s32)&a1);
            }
            count++;
        } else {
            if (id != 0) {
                continue;
            }
            if (count >= lo && count < hi) {
                VarInit(&a2, arg->pkt->val, arg->type[1]);
                b2.type = 2;
                b2.value = i;
                ScriptArrayType_Append((s32)((u8 *)&gScriptArrayType), (u8 *)&a2, (s32)&b2);
                ScriptVariant_dtor((s32)&b2);
                ScriptVariant_dtor((s32)&a2);
            }
            count++;
        }
    }
    ScriptVariant_SetUlong(arg->f14, count);
}
#pragma thumb reset
