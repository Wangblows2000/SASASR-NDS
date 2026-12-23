#include <nitro/types.h>

typedef struct {
    void *f0;
    u32 f4;
} UnkArgs_0205040c;

typedef struct {
    u8 pad0[0xc];
    UnkArgs_0205040c *fc;
    s32 f10;
    u8 f14[1];
} UnkReq_0205040c;

extern void *data_027e018c;
extern void *gFrontEnd;
extern u8 *gGameData;
void *NetManager_GetSession(void *);
BOOL NetSession_IsPlayerActive(void *, u32);
u8 *FrontEnd_GetPlayerData(void *, u32, s32);
BOOL SaveData_GetBit(void *, void *, void *);
void ScriptVariant_SetInt(void *, s32);

#pragma thumb on
void ScriptNet_IsTrackOwned(void *unused, UnkReq_0205040c *o)
{
    UnkArgs_0205040c *a;
    s32 ok;
    u32 i;
    void *x;
    u32 id;
    a = o->fc;
    ok = 1;
    x = a->f0;
    if (o->f10 > 1) {
        id = a->f4;
        if (NetSession_IsPlayerActive(NetManager_GetSession(data_027e018c), id)) {
            u8 *p = FrontEnd_GetPlayerData(gFrontEnd, id, 1);
            if (p != 0 && !SaveData_GetBit(gGameData + 0x174, x, p + 0xe))
                ok = 0;
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (NetSession_IsPlayerActive(NetManager_GetSession(data_027e018c), i)) {
                u8 *p = FrontEnd_GetPlayerData(gFrontEnd, i, 1);
                if (p != 0 && !SaveData_GetBit(gGameData + 0x174, x, p + 0xe))
                    ok = 0;
            }
        }
    }
    ScriptVariant_SetInt(o->f14, ok);
}
#pragma thumb reset
