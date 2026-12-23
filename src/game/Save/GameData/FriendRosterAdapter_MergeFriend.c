#include <w5/rec.h>
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void MI_CpuFill8(void *p, int v, u32 n);

#pragma thumb on
void FriendRosterAdapter_MergeFriend(UnkStruct_RecHolder *p, u32 a, u32 b) {
    UnkStruct_RecOwner *o = p->obj;
    if (o->tab[a].name[0] != 0 && o->tab[b].name[0] == 0) {
        MI_CpuCopy8(o->tab[a].name, o->tab[b].name, 0xb);
    }
    if (o->tab[a].v != 0 && o->tab[b].v == 0) {
        o->tab[b].v = o->tab[a].v;
    }
    MI_CpuFill8(o->tab[a].name, 0, 0xb);
    o->tab[a].v = 0;
}
#pragma thumb reset
