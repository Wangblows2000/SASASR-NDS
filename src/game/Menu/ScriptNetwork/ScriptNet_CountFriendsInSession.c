#include <nitro/types.h>
#include <w14/player.h>

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} UnkEnt_02050aac;

extern u8 *gGameData;
s32 NetSession_GetPlayerFriendId(void *, u32);
BOOL DWC_IsValidFriendData(void *);

#pragma thumb on
void ScriptNet_CountFriendsInSession(void *unused, UnkReq_w14 *o)
{
    s32 count = 0;
    u32 i;
    for (i = 0; i < 4; i++) {
        if (NetSession_IsPlayerActive(NetManager_GetSession(data_027e018c), i)) {
            s32 id = NetSession_GetPlayerFriendId(NetManager_GetSession(data_027e018c), i);
            u32 j;
            for (j = 0; j < 0x40; j++) {
                UnkEnt_02050aac *e = (UnkEnt_02050aac *)(gGameData + 0x5cc) + j;
                if (DWC_IsValidFriendData(gGameData + 0x2ac + j * 0xc) && e->f10 == id) {
                    count++;
                    break;
                }
            }
        }
    }
    ScriptVariant_SetInt(o->f14, count);
}
#pragma thumb reset
