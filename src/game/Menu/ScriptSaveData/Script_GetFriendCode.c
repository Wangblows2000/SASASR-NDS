#include <nitro/types.h>
#include <w15/var.h>

typedef struct {
    u32 idx;
} UnkPkt_0205363c;

typedef struct {
    u8 pad0[0xc];
    UnkPkt_0205363c *pkt;
    s32 mode;
    u8 f14[4];
} UnkArg_0205363c;

typedef struct { s32 p; } UnkVal_0205363c;

extern u8 *gGameData;
u64 DWC_GetFriendKey(void *);
void ScriptSaveData_FormatFriendKey(u64, char *);
s32 VMRefString_CreateWithLength(const char *, s32);
void ScriptValue_AddRef(UnkVal_0205363c, u8);

#pragma thumb on
static inline void VarInit(UnkVar_w15 *v, s32 a, u8 b) {
    v->a = a;
    v->b = b;
    ScriptValue_AddRef(*(UnkVal_0205363c *)&v->a, b);
}

static inline void IdToStr(u64 id, char *buf) {
    char *b = buf;
    if (id != 0) {
        ScriptSaveData_FormatFriendKey(id, b);
    } else {
        b[0] = 0;
    }
}

void Script_GetFriendCode(void *unused, UnkArg_0205363c *arg)
{
    if (arg->mode > 0 && arg->pkt->idx < 0x40) {
        u64 id = DWC_GetFriendKey(gGameData + 0x2ac + arg->pkt->idx * 0xc);
        if (id == 0) {
            id = *(u64 *)(gGameData + arg->pkt->idx * 0x14 + 0x5cc);
        }
        char buf[0x14] = {0};
        UnkVar_w15 v;
        IdToStr(id, buf);
        VarInit(&v, VMRefString_CreateWithLength(buf, 0x10) + 2, 5);
        ScriptVariant_Assign(arg->f14, &v);
        ScriptVariant_dtor(&v);
    } else {
        u64 id = *(u64 *)(gGameData + 0x5c4);
        char buf[0x10] = {0};
        UnkVar_w15 v;
        ScriptSaveData_FormatFriendKey(id, buf);
        VarInit(&v, VMRefString_CreateWithLength(buf, 0x10) + 2, 5);
        ScriptVariant_Assign(arg->f14, &v);
        ScriptVariant_dtor(&v);
    }
}
#pragma thumb reset
