#include <nitro/types.h>
#pragma thumb on
typedef struct { u8 pad[4]; u8 f4; } UnkMsg_0204a104;
extern void *data_027e018c;
u8 *NetManager_GetSession(void *);
void NetSession_OnTimedMessage(u8 *, UnkMsg_0204a104 *);
void FriendKeyExchange_OnMessage(u8 *, UnkMsg_0204a104 *);
void FrontEnd_OnNetMessage(void *o, UnkMsg_0204a104 *m) {
    switch (m->f4) {
    case 1:
        NetSession_OnTimedMessage(NetManager_GetSession(data_027e018c), m);
        break;
    case 2:
        FriendKeyExchange_OnMessage(NetManager_GetSession(data_027e018c) + 0x440, m);
        break;
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        break;
    }
}
#pragma thumb reset
