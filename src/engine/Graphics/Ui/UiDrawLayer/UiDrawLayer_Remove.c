// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkNode_02065e00 {
    u32 f0;
    UnkNode_02065e00 *next;
    UnkNode_02065e00 *prev;
};

struct UnkList_02065e00 {
    UnkNode_02065e00 *head;
    UnkNode_02065e00 *tail;
    u32 count;
};

struct UnkMgr_02065e00 {
    u8 pad0[0x14];
    UnkList_02065e00 lists[2];
};

struct UnkObj_02065e00 {
    u8 pad0[0x18];
    UnkNode_02065e00 node;
    u8 pad24[0xce - 0x24];
    u8 b0 : 6;
    u8 b6 : 2;
};

static inline s32 Idx(UnkObj_02065e00 *o) { if (o->b6 == 1) return 0; return 1; }
extern "C" void UiDrawLayer_Remove(UnkMgr_02065e00 *m, UnkObj_02065e00 *o) {
    s32 idx;
    switch (o->b6) {
    case 1:
        idx = 0;
        break;
    default:
        idx = 1;
        break;
    }
    if (o->node.prev != 0) {
        o->node.prev->next = o->node.next;
    } else {
        m->lists[idx].head = o->node.next;
    }
    if (o->node.next != 0) {
        o->node.next->prev = o->node.prev;
    } else {
        m->lists[idx].tail = o->node.prev;
    }
    o->node.next = 0;
    o->node.prev = 0;
    m->lists[idx].count--;
}

#pragma thumb reset
