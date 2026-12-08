// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkNode_02065f48 {
    void *obj;
    UnkNode_02065f48 *next;
    UnkNode_02065f48 *prev;
};

struct UnkList_02065f48 {
    UnkNode_02065f48 *head;
    UnkNode_02065f48 *tail;
    u32 count;
};

extern "C" BOOL func_02065fc4(UnkNode_02065f48 *, UnkNode_02065f48 *);

extern "C" void func_02065f48(UnkList_02065f48 *l) {
    UnkNode_02065f48 *next;
    BOOL flag;
    UnkNode_02065f48 *cur;
    UnkNode_02065f48 *n;
    UnkNode_02065f48 *p;
    if (l->count < 2) {
        return;
    }
    cur = l->head;
    n = cur->next;
    while (n != 0) {
        next = n->next;
        if (func_02065fc4(n, cur)) {
            cur->next = n->next;
            if (cur->next != 0) {
                cur->next->prev = cur;
            } else {
                l->tail = cur;
            }
            p = cur->prev;
            goto check;
            do {
                cur = p;
                p = p->prev;
            check:
                flag = FALSE;
                if (p != 0 && func_02065fc4(n, p)) {
                    flag = TRUE;
                }
            } while (flag);
            n->prev = cur->prev;
            n->next = cur;
            cur->prev = n;
            if (n->prev != 0) {
                n->prev->next = n;
            } else {
                l->head = n;
            }
            if (next != 0) {
                cur = next->prev;
            }
        } else {
            cur = n;
        }
        n = next;
    }
}

#pragma thumb reset
