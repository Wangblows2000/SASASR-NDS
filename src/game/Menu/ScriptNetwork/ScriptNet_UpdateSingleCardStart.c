#include <nitro/types.h>

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
} UnkPkt_020517d8;

typedef struct {
    u8 pad0[0xc];
    UnkPkt_020517d8 *pkt;
    s32 mode;
    u8 f14[4];
} UnkArg_020517d8;

typedef struct {
    u8 pad0[0x58];
    u16 f58;
    u8 pad5a[2];
    u8 a : 4;
    u8 b : 4;
    u8 c : 4;
    u8 d : 4;
} UnkCfg_020517d8;

extern void *data_027e018c;
void ScriptVariant_SetInt(void *, s32);
void *NetManager_GetWfsShare(void *);
s32 NetManager_GetLinkType(void *);
void *NetManager_CreateWfsShare(void *);
void NetManager_StartHostLink(void *, s32, s32);
u8 *NetManager_GetHostLink(void *);
UnkCfg_020517d8 *WirelessHostLink_GetGameInfo(void *);
void WfsShare_Begin(void *, s32);
s32 WfsShare_GetCurrentBitmap(void *);
BOOL WfsShare_HasReceivedPacket(void *);
void WirelessHostLink_RequestSetMpFrequency(void *, s32);
void WirelessHostLink_RequestCloseEntry(void *);

#pragma thumb on
void ScriptNet_UpdateSingleCardStart(void *unused, UnkArg_020517d8 *arg)
{
    ScriptVariant_SetInt(arg->f14, 0);
    if (NetManager_GetWfsShare(data_027e018c) == 0 && NetManager_GetLinkType(data_027e018c) == 0 &&
        NetManager_CreateWfsShare(data_027e018c) != 0) {
        UnkCfg_020517d8 *c;
        NetManager_StartHostLink(data_027e018c, 0, 2);
        NetManager_GetHostLink(data_027e018c)[0x31d7] = 0;
        WirelessHostLink_GetGameInfo(NetManager_GetHostLink(data_027e018c))->f58 = 1;
        WfsShare_Begin(NetManager_GetWfsShare(data_027e018c), 1);
        c = WirelessHostLink_GetGameInfo(NetManager_GetHostLink(data_027e018c));
        c->a = (u8)arg->pkt->f0;
        c->b = (u8)arg->pkt->f4;
        c->c = (u8)arg->pkt->f8;
        c->d = (u8)arg->pkt->fc;
    }
    if (NetManager_GetWfsShare(data_027e018c) != 0 && WfsShare_GetCurrentBitmap(NetManager_GetWfsShare(data_027e018c)) == 3 &&
        WfsShare_HasReceivedPacket(NetManager_GetWfsShare(data_027e018c))) {
        WirelessHostLink_RequestSetMpFrequency(NetManager_GetHostLink(data_027e018c), 0);
        WirelessHostLink_RequestCloseEntry(NetManager_GetHostLink(data_027e018c));
        ScriptVariant_SetInt(arg->f14, 1);
    }
}
#pragma thumb reset
