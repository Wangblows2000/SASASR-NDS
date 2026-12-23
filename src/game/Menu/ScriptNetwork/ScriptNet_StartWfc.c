#include <nitro/types.h>

typedef struct {
    void *a;
    void *b;
    s32 c;
    void *d;
    s32 e;
} UnkArgs_0204f514;

extern void *data_027e018c;
extern u8 *gGameData;
BOOL NetManager_GetLinkType(void *);
void *NetManager_GetSession(void *);
void NetSession_Reset(void *);
BOOL NetManager_StartWfcLink(void *, UnkArgs_0204f514 *);
void ScriptVariant_SetInt(void *, s32);

#pragma thumb on
void ScriptNet_StartWfc(void *unused, u8 *o)
{
    UnkArgs_0204f514 args;
    if (NetManager_GetLinkType(data_027e018c) == 0) {
        u8 *q;
        u8 *a;
        NetSession_Reset(NetManager_GetSession(data_027e018c));
        q = gGameData + 0x118;
        a = 0;
        if (q != 0)
            a = q + 0x154;
        args.a = a;
        args.b = gGameData + 0x2ac;
        args.c = 0x40;
        args.d = gGameData + 0x5cc;
        args.e = 0x14;
        if (NetManager_StartWfcLink(data_027e018c, &args)) {
            ScriptVariant_SetInt(o + 0x14, 1);
            return;
        }
    }
    ScriptVariant_SetInt(o + 0x14, 0);
}
#pragma thumb reset
