#include <nitro/types.h>
#include <w15/var.h>

typedef struct {
    u8 language;
    u8 favoriteColor;
    u8 month;
    u8 day;
    u16 nickName[11];
    u16 nickNameLength;
    u16 comment[27];
    u16 commentLength;
} UnkOwnerInfo_02052be4;

typedef struct {
    u32 f0;
} UnkPkt_02052be4;

typedef struct {
    u8 pad0[0xc];
    UnkPkt_02052be4 *pkt;
    s32 mode;
    u8 f14[4];
} UnkArg_02052be4;

extern char data_02108850[];
void OS_GetOwnerInfo(UnkOwnerInfo_02052be4 *);
s32 VMRefString_Create(const char *);
s32 VMRefString_CreateWithLength(const char *);
typedef struct { s32 p; } UnkVal_02052be4;
void ScriptValue_AddRef(UnkVal_02052be4, u8);

#pragma thumb on
static inline void VarInit(UnkVar_w15 *v, s32 a, u8 b) {
    v->a = a;
    v->b = b;
    ScriptValue_AddRef(*(UnkVal_02052be4 *)&v->a, b);
}

void Script_GetOwnerInfo(void *unused, UnkArg_02052be4 *arg)
{
    UnkOwnerInfo_02052be4 info;
    u32 key = arg->pkt->f0;
    OS_GetOwnerInfo(&info);
    switch (key) {
    case 0x003f4d34: {
        UnkVar_w15 v;
        VarInit(&v, VMRefString_Create(data_02108850) + 2, 5);
        ScriptVariant_Assign(arg->f14, &v);
        ScriptVariant_dtor(&v);
        break;
    }
    case 0xe77a2233: {
        char buf[27] = {0};
        UnkVar_w15 v;
        s32 len = info.commentLength;
        u8 i;
        for (i = 0; i < len; i++) {
            buf[i] = info.comment[i];
        }
        buf[len] = 0;
        VarInit(&v, VMRefString_CreateWithLength(buf) + 2, 5);
        ScriptVariant_Assign(arg->f14, &v);
        ScriptVariant_dtor(&v);
        break;
    }
    case 0x19632475: {
        UnkVar_w15 v;
        v.a = info.favoriteColor;
        v.b = 2;
        ScriptVariant_Assign(arg->f14, &v);
        ScriptVariant_dtor(&v);
        break;
    }
    case 0xd0d1dd8f: {
        UnkVar_w15 v;
        v.a = info.language;
        v.b = 2;
        ScriptVariant_Assign(arg->f14, &v);
        ScriptVariant_dtor(&v);
        break;
    }
    }
}
#pragma thumb reset
