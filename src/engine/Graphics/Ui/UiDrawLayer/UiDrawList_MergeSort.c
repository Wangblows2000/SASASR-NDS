// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on
struct UnkNode_02066048 {
    void *obj;
    UnkNode_02066048 *next;
    UnkNode_02066048 *prev;
};

struct UnkList_02066048 {
    UnkNode_02066048 *head;
    UnkNode_02066048 *tail;
    u32 count;
};

extern "C" BOOL UiDrawList_ComesBefore(UnkNode_02066048 *, UnkNode_02066048 *);

extern "C" UnkNode_02066048 *UiDrawList_MergeSort(UnkList_02066048 *l, UnkNode_02066048 *first, u32 n, UnkNode_02066048 **out) {
    UnkNode_02066048 *mid;
    UnkNode_02066048 *end;
    UnkNode_02066048 *b;
    UnkNode_02066048 *a;
    UnkNode_02066048 *next;
    s32 h1;
    s32 h2;
    if (n == 2) {
        b = first->next;
        if (UiDrawList_ComesBefore(b, first)) {
            first->next = b->next;
            b->next = first;
            b->prev = first->prev;
            first->prev = b;
            if (first->next != 0) {
                first->next->prev = first;
            }
            if (b->prev != 0) {
                b->prev->next = b;
            }
            if (b->prev == 0) {
                l->head = b;
            }
            if (first->next == 0) {
                l->tail = first;
            }
            *out = first->next;
            return b;
        }
        *out = b->next;
        return first;
    }
    h1 = n >> 1;
    h2 = n - h1;
    if (h1 > 1) {
        first = UiDrawList_MergeSort(l, first, h1, &mid);
    } else {
        mid = first->next;
    }
    if (h2 > 1) {
        mid = UiDrawList_MergeSort(l, mid, h2, &end);
    } else {
        end = mid->next;
    }
    b = mid;
    a = first;
    for (;;) {
        if (UiDrawList_ComesBefore(b, a)) {
            next = b->next;
            b->prev->next = next;
            if (next != 0) {
                next->prev = b->prev;
            } else {
                l->tail = b->prev;
            }
            b->prev = a->prev;
            b->next = a;
            a->prev = b;
            if (b->prev != 0) {
                b->prev->next = b;
            } else {
                l->head = b;
            }
            if (a->next == 0) {
                l->tail = a;
            }
            if (a == first) {
                first = b;
            }
            b = next;
            if (next == end) {
                break;
            }
        } else {
            a = a->next;
            if (a == b) {
                break;
            }
        }
    }
    *out = end;
    return first;
}

#pragma thumb reset
