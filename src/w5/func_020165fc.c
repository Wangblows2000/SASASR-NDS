#include <w5/rec.h>
void func_020d5208(const void *src, void *dst, u32 n);
void func_020d5174(void *p, int v, u32 n);

#pragma thumb on
void func_020165fc(UnkStruct_RecHolder *p, u32 a, u32 b) {
    UnkStruct_RecOwner *o = p->obj;
    if (o->tab[a].name[0] != 0 && o->tab[b].name[0] == 0) {
        func_020d5208(o->tab[a].name, o->tab[b].name, 0xb);
    }
    if (o->tab[a].v != 0 && o->tab[b].v == 0) {
        o->tab[b].v = o->tab[a].v;
    }
    func_020d5174(o->tab[a].name, 0, 0xb);
    o->tab[a].v = 0;
}
#pragma thumb reset
