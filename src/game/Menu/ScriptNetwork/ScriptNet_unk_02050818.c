#include <nitro/types.h>

typedef struct { u32 v; } H_02050818;
typedef struct { H_02050818 h; s32 type; } V_02050818;

typedef struct UnkArg_02050818 {
    u8 pad0[8];
    u8 *type;   /* 0x08 */
    u32 *val;   /* 0x0c */
    s32 count;  /* 0x10 */
} UnkArg_02050818;

typedef struct {
    u8 pad0[9];
    u8 a : 2;
    u8 b : 1;
} UnkPlayer_02050818;

extern void *data_027e018c;
extern void *gFrontEnd;
extern u8 gScriptArrayType[];
void *NetManager_GetSession(void *);
u32 NetSession_GetLocalPlayer(void *);
UnkPlayer_02050818 *FrontEnd_GetPlayerData(void *, u32, s32);
void ScriptValue_AddRef(H_02050818 h, s32 type);
V_02050818 *ScriptArrayType_GetAt(void *self, V_02050818 *v, s32 i);
s32 ScriptVariant_ToInt(V_02050818 *v);
void ScriptVariant_dtor(V_02050818 *v);

#pragma thumb on

static inline void Get(UnkArg_02050818 *a, u32 *t) { *t = *a->type; }
static inline void MakeVar(V_02050818 *v, UnkArg_02050818 *a) {
    s32 type; Get(a, (u32 *)&type);
    v->h.v = *a->val;
    v->type = type;
    ScriptValue_AddRef(v->h, type);
}

void ScriptNet_unk_02050818(s32 p0, UnkArg_02050818 *p1) {
    V_02050818 a;
    V_02050818 c;
    UnkPlayer_02050818 *pl;
    pl = FrontEnd_GetPlayerData(gFrontEnd, NetSession_GetLocalPlayer(NetManager_GetSession(data_027e018c)), 1);
    if (pl != NULL) {
        MakeVar(&a, p1);
        pl->b = (u8)ScriptVariant_ToInt(ScriptArrayType_GetAt(gScriptArrayType, &a, 0));
        ScriptVariant_dtor(&a);
        MakeVar(&c, p1);
        pl->a = (u8)ScriptVariant_ToInt(ScriptArrayType_GetAt(gScriptArrayType, &c, 1));
        ScriptVariant_dtor(&c);
    }
}

#pragma thumb reset
