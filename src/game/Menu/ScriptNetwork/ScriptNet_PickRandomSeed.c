#include <nitro/types.h>
#include <w13/rand.h>

extern void *data_027e018c;
extern void *gFrontEnd;
extern UnkRand_w13 gRandom;
void *NetManager_GetSession(void *);
u32 NetSession_GetLocalPlayer(void *);
BOOL NetSession_IsPlayerActive(void *, u32);
u8 *FrontEnd_GetPlayerData(void *, u32, s32);

#pragma thumb on
void ScriptNet_PickRandomSeed(void)
{
    u32 me;
    u32 i = 0;
    for (; i < 4; i++) {
        me = NetSession_GetLocalPlayer(NetManager_GetSession(data_027e018c));
        if (NetSession_IsPlayerActive(NetManager_GetSession(data_027e018c), i) && i == me) {
            u32 r;
            r = Rand32_w13(&gRandom, 0x80);
            FrontEnd_GetPlayerData(gFrontEnd, me, 1)[5] = (u8)((r & 0x7f) | 0x80);
            return;
        }
    }
}
#pragma thumb reset
