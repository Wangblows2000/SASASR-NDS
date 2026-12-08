// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkNode_02065e58 {
    W20Obj *obj;
    UnkNode_02065e58 *next;
    UnkNode_02065e58 *prev;
};

struct UnkList_02065e58 {
    UnkNode_02065e58 *head;
    UnkNode_02065e58 *tail;
    u32 count;
};

struct UnkMgr_02065e58 {
    u8 pad0[0x14];
    UnkList_02065e58 lists[2];
};

struct UnkCmp_02065e58 {
    u32 f0;
};

extern u8 data_02118c84;
extern u8 data_02118c85[];
extern u8 data_02118c87[];
extern "C" void func_02065f48(UnkList_02065e58 *);
extern "C" void func_02066048(UnkList_02065e58 *, UnkNode_02065e58 *, u32, UnkCmp_02065e58 *);
extern "C" void func_02067bd0(void);
extern "C" void func_02067c34(void);
extern "C" BOOL func_02063b24(W20Obj *);

extern "C" void func_02065e58(UnkMgr_02065e58 *m, u32 idx) {
    UnkNode_02065e58 *n;
    if (data_02118c85[idx]) {
        func_02065f48(&m->lists[idx]);
        data_02118c85[idx] = 0;
    }
    if (data_02118c84 && data_02118c87[idx]) {
        u32 cnt = m->lists[idx].count;
        if (cnt >= 2) {
            if (cnt < 10) {
                func_02065f48(&m->lists[idx]);
            } else {
                UnkCmp_02065e58 c;
                func_02066048(&m->lists[idx], m->lists[idx].head, cnt, &c);
            }
        }
        data_02118c87[idx] = 0;
    }
    func_02067bd0();
    n = m->lists[idx].head;
    while (n != 0) {
        s32 r = n->obj->v13();
        UnkNode_02065e58 *cur = n;
        n = n->next;
        if (data_02118c84 && r == 0 && !func_02063b24(cur->obj) && cur->obj->b1) {
            cur->obj->v17();
        }
    }
    func_02067c34();
}

#pragma thumb reset
