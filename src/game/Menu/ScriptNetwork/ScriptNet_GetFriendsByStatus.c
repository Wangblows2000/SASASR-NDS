#include <nitro/types.h>
#include <w15/var.h>

typedef struct {
    s32 id;
    s32 val;
    u32 lo;
    u32 start;
    u32 hi;
} UnkPkt_02050b3c;

typedef struct {
    u8 pad0[8];
    u8 *type;
    UnkPkt_02050b3c *pkt;
    s32 mode;
    u8 f14[4];
} UnkArg_02050b3c;

extern u8 *gGameData;
extern void *data_027e018c;
extern u8 gScriptArrayType[];
void ScriptVariant_SetUlong(void *, u32);
typedef struct { s32 p; } UnkVal_02050b3c;
void ScriptValue_AddRef(UnkVal_02050b3c, u8);
void ScriptArrayType_GetLength(void *, UnkVar_w15 *);
void ScriptArrayType_Append(void *, UnkVar_w15 *, UnkVar_w15 *);
BOOL DWC_IsValidFriendData(void *);
s32 NetManager_GetLinkType(void *);
BOOL FriendRoster_IsFriendConfirmed(void *, u32);
void *NetManager_GetWfcLink(void *);
s32 WfcLink_GetFriendStatus(void *, u32, void *);

#pragma thumb on
/* the handle is built in a 4-byte temporary first; each use costs one dead stack slot */
static inline void VarInit(UnkVar_w15 *v, s32 a, u8 b) {
    UnkVal_02050b3c t;
    t.p = a;
    *(UnkVal_02050b3c *)&v->a = t;
    v->b = b;
    ScriptValue_AddRef(*(UnkVal_02050b3c *)&v->a, b);
}

void ScriptNet_GetFriendsByStatus(void *unused, UnkArg_02050b3c *arg) {
    UnkVar_w15 v;
    UnkVar_w15 a1, b1, a2, b2;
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
    ScriptArrayType_GetLength(gScriptArrayType, &v);
    ScriptVariant_dtor(&v);
    for (i = 0; i < 0x40; i++) {
        if (!DWC_IsValidFriendData(gGameData + 0x2ac + i * 0xc)) {
            continue;
        }
        if (NetManager_GetLinkType(data_027e018c) == 3 && FriendRoster_IsFriendConfirmed(gGameData + 0x26c, i)) {
            if (NetManager_GetWfcLink(data_027e018c) == 0) {
                continue;
            }
            if (id != WfcLink_GetFriendStatus(NetManager_GetWfcLink(data_027e018c), i, 0)) {
                continue;
            }
            if (count >= lo && count < hi) {
                VarInit(&a1, arg->pkt->val, arg->type[1]);
                b1.b = 2;
                b1.a = i;
                ScriptArrayType_Append(gScriptArrayType, &a1, &b1);
                ScriptVariant_dtor(&b1);
                ScriptVariant_dtor(&a1);
            }
            count++;
        } else {
            if (id != 0) {
                continue;
            }
            if (count >= lo && count < hi) {
                VarInit(&a2, arg->pkt->val, arg->type[1]);
                b2.b = 2;
                b2.a = i;
                ScriptArrayType_Append(gScriptArrayType, &a2, &b2);
                ScriptVariant_dtor(&b2);
                ScriptVariant_dtor(&a2);
            }
            count++;
        }
    }
    ScriptVariant_SetUlong(arg->f14, count);
}
#pragma thumb reset
