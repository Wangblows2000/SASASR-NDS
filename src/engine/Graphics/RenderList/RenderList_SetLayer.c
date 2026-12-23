#include <nitro/types.h>

typedef struct UnkStruct_02039c14_obj {
    u8 pad0[0xc];
    s16 idx;
    u8 pade;
    u8 list;
} UnkStruct_02039c14_obj;

typedef struct UnkStruct_02039c14 {
    u32 pad0;
    UnkStruct_02039c14_obj *lists[4][512];
    s32 count[4];
} UnkStruct_02039c14;

#pragma thumb on

void RenderList_SetLayer(UnkStruct_02039c14 *m, UnkStruct_02039c14_obj *o, int list) {
    s32 idx = o->idx;
    int cur = o->list;
    if (list != cur) {
        (m->lists[cur][idx] = m->lists[cur][(u32)(m->count[cur] - 1)])->idx = idx;
        m->count[cur]--;
        m->lists[list][m->count[list]] = o;
        o->list = list;
        o->idx = m->count[list];
        m->count[list]++;
    }
}

#pragma thumb reset
