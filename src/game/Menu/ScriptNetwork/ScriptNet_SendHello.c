#include <nitro/types.h>

extern void *data_027e018c;
void *NetManager_GetSession(void *);
u32 NetSession_GetLocalPlayer(void *);
void NetManager_SendData(void *, void *, s32, s32);

#pragma thumb on
void ScriptNet_SendHello(void)
{
    u8 buf[8];
    buf[0] = 3;
    buf[1] = NetSession_GetLocalPlayer(NetManager_GetSession(data_027e018c));
    buf[2] = 'H';
    buf[3] = 'E';
    buf[4] = 'L';
    buf[5] = 'L';
    buf[6] = 'O';
    buf[7] = 0;
    NetManager_SendData(data_027e018c, buf, 8, -1);
}
#pragma thumb reset
