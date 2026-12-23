#include <nitro/types.h>
#pragma thumb on
typedef struct { u8 pad[0x788]; u32 f788; } UnkStruct_0204a448;
extern void *data_027e018c;
s32 NetManager_GetLinkType(void *);
void *NetManager_GetWfcLink(void *);
void WfcLink_RequestUpdateServers(void *);
void WfcLink_UpdateOwnStatus(void *);
void FrontEnd_UpdateHostGameInfo(UnkStruct_0204a448 *);
void FrontEnd_UpdateHostList(UnkStruct_0204a448 *);
void FrontEnd_UpdateNetGames(UnkStruct_0204a448 *o) {
    if (NetManager_GetLinkType(data_027e018c) == 1) {
        FrontEnd_UpdateHostGameInfo(o);
    } else if (NetManager_GetLinkType(data_027e018c) == 2) {
        FrontEnd_UpdateHostList(o);
    } else if (NetManager_GetLinkType(data_027e018c) == 3) {
        if (*(u32 *)0x02fffc3c > o->f788 + 0x708) {
            WfcLink_RequestUpdateServers(NetManager_GetWfcLink(data_027e018c));
            o->f788 = *(u32 *)0x02fffc3c;
        }
        WfcLink_UpdateOwnStatus(NetManager_GetWfcLink(data_027e018c));
    }
}
#pragma thumb reset
