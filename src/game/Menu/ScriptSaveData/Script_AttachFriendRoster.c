#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 b[0xc]; } UnkBuf_020534d8;
extern u8 *gGameData;
extern void *data_027e018c;
u8 *NetManager_GetSession(void *p);
void DWC_CheckUserData(u8 *p);
void FriendRoster_UpdateFriendKey(u8 *p);
void DWC_CreateExchangeToken(u8 *p, UnkBuf_020534d8 *b);
void NetSession_SetLocalFriendData(u8 *p, UnkBuf_020534d8 *b);

void Script_AttachFriendRoster(void) {
    UnkBuf_020534d8 buf;
    u8 *p;
    u8 *g;
    *(u8 **)(gGameData + 0x148c) = gGameData + 0x26c;
    p = gGameData + 0x1488;
    *(u8 **)(NetManager_GetSession(data_027e018c) + 0x468) = p;
    g = gGameData;
    DWC_CheckUserData(g + 0x26c);
    FriendRoster_UpdateFriendKey(gGameData + 0x26c);
    DWC_CreateExchangeToken(g + 0x26c, &buf);
    NetSession_SetLocalFriendData(NetManager_GetSession(data_027e018c), &buf);
}

#pragma thumb reset
