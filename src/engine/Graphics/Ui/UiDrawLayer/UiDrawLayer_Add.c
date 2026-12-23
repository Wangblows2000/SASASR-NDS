// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkNode_02065d04 {
    u32 f0;
    UnkNode_02065d04 *prev;
    UnkNode_02065d04 *next;
};

struct UnkList_02065d04 {
    UnkNode_02065d04 *last;
    UnkNode_02065d04 *first;
    u32 f8;
};

struct UnkOwner_02065d04 {
    u8 pad0[0x14];
    UnkList_02065d04 lists[2];
};

struct UnkObj_02065d04 {
    u8 pad0[0x18];
    UnkNode_02065d04 node;
    u8 pad24[0xce - 0x24];
    u8 lo : 6;
    u8 mode : 2;
};

extern "C" {
extern u8 sUiDeferSort;
extern u8 sHasAppended[];
void UiDrawList_Append(UnkList_02065d04 *l, UnkNode_02065d04 *n);
BOOL UiDrawList_ComesBefore(UnkNode_02065d04 *a, UnkNode_02065d04 *b);
}

extern "C" void UiDrawLayer_Add(UnkOwner_02065d04 *p, UnkObj_02065d04 *o) {
    s32 k = 0;
    if (o->mode != 1) {
        k = 1;
    }
    if (sUiDeferSort == 0) {
        UnkNode_02065d04 *nx;
        UnkNode_02065d04 *pv;
        UiDrawList_Append(&p->lists[k], &o->node);
        nx = o->node.next;
        pv = o->node.prev;
        if (nx != NULL && UiDrawList_ComesBefore(&o->node, nx)) {
            do {
                o->node.next = nx->next;
                nx->next = &o->node;
                if (o->node.next != NULL) {
                    o->node.next->prev = &o->node;
                } else {
                    p->lists[k].last = &o->node;
                }
                nx->prev = o->node.prev;
                o->node.prev = nx;
                if (nx->prev != NULL) {
                    nx->prev->next = nx;
                } else {
                    p->lists[k].first = nx;
                }
                nx = o->node.next;
            } while (nx != NULL && UiDrawList_ComesBefore(&o->node, nx));
        } else if (pv != NULL && UiDrawList_ComesBefore(pv, &o->node)) {
            do {
                pv->next = o->node.next;
                o->node.next = pv;
                if (pv->next != NULL) {
                    pv->next->prev = pv;
                } else {
                    p->lists[k].last = pv;
                }
                o->node.prev = pv->prev;
                pv->prev = &o->node;
                if (o->node.prev != NULL) {
                    o->node.prev->next = &o->node;
                } else {
                    p->lists[k].first = &o->node;
                }
                pv = o->node.prev;
            } while (pv != NULL && UiDrawList_ComesBefore(pv, &o->node));
        }
    } else {
        UiDrawList_Append(&p->lists[k], &o->node);
        sHasAppended[k] = 1;
    }
}

#pragma thumb reset
