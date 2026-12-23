#include <nitro/types.h>

typedef struct {
    u8 id;
    u8 pad1[3];
    void *bufs[2];
} UnkChan_0204a364;

typedef struct {
    u8 pad0[0x91c];
    s32 f91c;
    UnkChan_0204a364 ch[4];
} UnkStruct_0204a364;

extern void *data_027e018c;
extern u8 *gGameData;
extern UnkStruct_0204a364 *gFrontEnd;
s32 NetManager_GetLinkType(void *);
void *NetManager_GetWfcLink(void *);
BOOL WfcLink_ConsumeUserDataDirty(void *);
BOOL WfcLink_ConsumeFriendsChanged(void *);
void GameData_SetLicenseDataDirty(void *);
void GameData_SetWfcDataDirty(void *);
void FriendRoster_UpdateFriendKey(void *);
void FrontEnd_UpdateSync(void *);
void *NetManager_GetSession(void *);
void NetSession_GetRemotePlayerMask(void *);
BOOL NetSession_IsJoined(void *);
u32 NetSession_GetLocalPlayer(void *);
u8 *NetSession_GetPlayerData(void *, u32);
void MI_CpuCopy8(const void *src, void *dst, u32 n);

#pragma thumb on
void FrontEnd_UpdateNetwork(void *o) {
    if (NetManager_GetLinkType(data_027e018c) == 3) {
        if (WfcLink_ConsumeUserDataDirty(NetManager_GetWfcLink(data_027e018c))) {
            GameData_SetLicenseDataDirty(gGameData);
            GameData_SetWfcDataDirty(gGameData);
            FriendRoster_UpdateFriendKey(gGameData + 0x26c);
        }
        if (WfcLink_ConsumeFriendsChanged(NetManager_GetWfcLink(data_027e018c))) {
            GameData_SetLicenseDataDirty(gGameData);
            GameData_SetWfcDataDirty(gGameData);
        }
    }
    if (NetManager_GetLinkType(data_027e018c) != 0) {
        FrontEnd_UpdateSync(o);
        NetSession_GetRemotePlayerMask(NetManager_GetSession(data_027e018c));
        if (NetSession_IsJoined(NetManager_GetSession(data_027e018c))) {
            u32 n = NetSession_GetLocalPlayer(NetManager_GetSession(data_027e018c));
            u8 *buf = NetSession_GetPlayerData(NetManager_GetSession(data_027e018c), n);
            UnkStruct_0204a364 *g = gFrontEnd;
            if (n < 4) {
                *buf++ = g->f91c;
                MI_CpuCopy8(g->ch[n].bufs[g->f91c], buf, 0x18);
                g->f91c++;
                if (g->f91c >= 2) {
                    g->f91c = 1;
                }
            }
        }
    }
}
#pragma thumb reset
