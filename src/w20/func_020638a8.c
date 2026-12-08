// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkList_02118c0c {
    u32 f0;
    W20Node *head;
    W20Node *tail;
};
extern UnkList_02118c0c data_02118c0c;

extern "C" void func_020638a8(W20Obj *p) {
    if (!p->b2 && !p->b5) {
        if (data_02118c0c.tail == 0) {
            data_02118c0c.head = &p->node;
            data_02118c0c.tail = &p->node;
            p->node.next = 0;
            p->node.prev = 0;
        } else {
            p->node.next = 0;
            p->node.prev = data_02118c0c.tail;
            data_02118c0c.tail->next = &p->node;
            data_02118c0c.tail = &p->node;
        }
        p->b2 = 1;
    }
}

#pragma thumb reset
