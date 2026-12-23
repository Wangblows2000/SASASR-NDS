#include <nitro/types.h>

#pragma thumb on

typedef struct UnkArg_0205372c {
    u8 pad0[0xc];
    char **val;    /* 0x0c */
    s32 count;     /* 0x10 */
    u8 f14[4];     /* 0x14 */
} UnkArg_0205372c;

typedef struct { u32 w[3]; } UnkId_0205372c;

extern void *data_027e018c;
extern u8 *gGameData;
s32 NetManager_GetLinkType(void *);
void *NetManager_GetWfcLink(void *);
BOOL WfcLink_CanChangeFriendList(void *);
void DWC_CreateFriendKeyToken(UnkId_0205372c *out, u64 id);
s32 FriendRoster_AddFriend(u8 *p, UnkId_0205372c *id, s32 a, s32 b);
void ScriptVariant_SetInt(void *p, s32 v);

void Script_AddFriendByCode(s32 p0, UnkArg_0205372c *p1) {
    s32 i;
    const char *str;
    u64 total;
    u64 mult;
    s32 pos;
    UnkId_0205372c id;
    if (NetManager_GetLinkType(data_027e018c) != 3 || WfcLink_CanChangeFriendList(NetManager_GetWfcLink(data_027e018c))) {
        str = p1->val[0];
        total = 0;
        mult = 1;
        for (i = 11, pos = 13; i >= 0; i--, pos--) {
            total += mult * (str[pos] - '0');
            mult *= 10;
            if (pos == 10 || pos == 5) pos--;
        }
        DWC_CreateFriendKeyToken(&id, total);
        ScriptVariant_SetInt(p1->f14, FriendRoster_AddFriend(gGameData + 0x26c, &id, 1, 0));
    } else {
        ScriptVariant_SetInt(p1->f14, 3);
    }
}

#pragma thumb reset
