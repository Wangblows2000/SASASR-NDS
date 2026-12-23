#include <nitro/types.h>

typedef struct { u32 v; } H_020508bc;
typedef struct { H_020508bc h; s32 type; } V_020508bc;

typedef struct UnkArg_020508bc {
    u8 pad0[8];
    u8 *type;   /* 0x08 */
    u32 *val;   /* 0x0c */
    s32 count;  /* 0x10 */
} UnkArg_020508bc;

typedef struct {
    u8 pad0[9];
    u8 a : 2;
    u8 b : 1;
} UnkPlayer_020508bc;

extern void *data_027e018c;
extern void *gFrontEnd;
extern u8 gScriptArrayType[];
void *NetManager_GetSession(void *);
u32 NetSession_GetLocalPlayer(void *);
UnkPlayer_020508bc *FrontEnd_GetPlayerData(void *, u32, s32);
void ScriptValue_AddRef(H_020508bc h, s32 type);
void ScriptArrayType_SetAt(void *self, V_020508bc *v, s32 i, V_020508bc *e);
void ScriptVariant_dtor(V_020508bc *v);

#pragma thumb on

static inline void Get(UnkArg_020508bc *a, u32 *t) { *t = *a->type; }
static inline void MakeVar(V_020508bc *v, UnkArg_020508bc *a) {
    s32 type; Get(a, (u32 *)&type);
    v->h.v = *a->val;
    v->type = type;
    ScriptValue_AddRef(v->h, type);
}

void ScriptNet_unk_020508bc(s32 p0, UnkArg_020508bc *p1) {
    V_020508bc a;
    V_020508bc b;
    V_020508bc c;
    V_020508bc d;
    u32 id;
    UnkPlayer_020508bc *pl;
    if (p1->count > 1) {
        id = p1->val[1];
    } else {
        id = NetSession_GetLocalPlayer(NetManager_GetSession(data_027e018c));
    }
    pl = FrontEnd_GetPlayerData(gFrontEnd, id, 1);
    if (pl != NULL) {
        MakeVar(&a, p1);
        b.h.v = pl->b;
        b.type = 2;
        ScriptArrayType_SetAt(gScriptArrayType, &a, 0, &b);
        ScriptVariant_dtor(&b);
        ScriptVariant_dtor(&a);
        MakeVar(&c, p1);
        d.h.v = pl->a;
        d.type = 2;
        ScriptArrayType_SetAt(gScriptArrayType, &c, 1, &d);
        ScriptVariant_dtor(&d);
        ScriptVariant_dtor(&c);
    }
}

#pragma thumb reset
