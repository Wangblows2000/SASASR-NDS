#include <nitro/types.h>
typedef struct {
    u8 pad0[0x358];
    u64 v;
} UnkStruct_02015430;
typedef struct { u32 a, b, c; } UnkStruct_02015430_t;
extern void *data_027e018c;
u64 DWC_CreateFriendKey(UnkStruct_02015430 *p);
void DWC_CreateExchangeToken(UnkStruct_02015430 *p, UnkStruct_02015430_t *t);
void *NetManager_GetSession(void *p);
void NetSession_SetLocalFriendData(void *p, UnkStruct_02015430_t *t);
void FriendRoster_FormatFriendKey(u64 v, char *buf);

#pragma thumb on
void FriendRoster_UpdateFriendKey(UnkStruct_02015430 *p) {
    UnkStruct_02015430_t t;
    char buf[16];
    u32 i;
    char *q;
    p->v = DWC_CreateFriendKey(p);
    DWC_CreateExchangeToken(p, &t);
    NetSession_SetLocalFriendData(NetManager_GetSession(data_027e018c), &t);
    q = buf;
    i = 16;
    do {
        *q++ = 0;
    } while (--i);
    FriendRoster_FormatFriendKey(p->v, buf);
}
#pragma thumb reset
