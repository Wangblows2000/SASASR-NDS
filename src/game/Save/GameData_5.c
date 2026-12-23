#include <nitro/types.h>
#include "game/Save/GameData.h"
#include "libs/NitroSDK/mi/mi_memory.h"

typedef struct UnkStruct_Rec UnkStruct_Rec;
typedef struct UnkStruct_RecOwner UnkStruct_RecOwner;

struct UnkStruct_Rec { u64 v; u8 name[0xc]; };

struct UnkStruct_RecOwner {
    u8 pad0[0x40];
    u8 ents[0x40][0xc];
    u8 pad340[0x360 - 0x340];
    UnkStruct_Rec tab[1];
};

#pragma thumb on
void FriendRosterAdapter_MergeFriend(FriendRosterAdapter *p, u32 a, u32 b) {
    UnkStruct_RecOwner *o = (UnkStruct_RecOwner *)p->roster;
    if (o->tab[a].name[0] != 0 && o->tab[b].name[0] == 0) {
        MI_CpuCopy8(o->tab[a].name, o->tab[b].name, 0xb);
    }
    if (o->tab[a].v != 0 && o->tab[b].v == 0) {
        o->tab[b].v = o->tab[a].v;
    }
    MI_CpuFill8(o->tab[a].name, 0, 0xb);
    o->tab[a].v = 0;
}

s32 FriendRosterAdapter_GetFriendData(u8 *p0, s32 p1) {
    return ((*(u32 *)((u8 *)p0 + 0x4) + 0x40) + ((s32)p1 * 0xc));
}

s64 FriendRosterAdapter_GetFriendKey(UnkObj_02016684 *o)
{
    return o->f4->f358;
}

s32 FriendRosterAdapter_GetUserData(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x4);
}

s32 FriendRosterAdapter_AddFriend(u8 *p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = ((s32 (*)())FriendRoster_AddFriend)(*(u32 *)((u8 *)p0 + 0x4), p1, p2, p3);
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

s32 _ZdlPv();

s32 FriendRosterAdapter_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset

