#include <nitro/types.h>
#include "w189/cblist.h"

#pragma thumb on
void func_020daac0(CbNode_w189 **head, CbNode_w189 *n, s32 key, s32 mode)
{
    u32 e;
    CbNode_w189 *cur;
    CbNode_w189 *prev;
    if (head != NULL) {
        n->key = key;
        e = func_020d83fc();
        cur = *head;
        prev = NULL;
        while (cur != NULL) {
            if (mode == 0 && cur->key > key) break;
            if (mode == 1 && cur->key >= key) break;
            prev = cur;
            cur = cur->next;
        }
        if (cur != NULL) {
            n->next = cur;
        } else {
            n->next = NULL;
        }
        if (prev != NULL) {
            prev->next = n;
        } else {
            *head = n;
        }
        func_020d8410(e);
    }
}
#pragma thumb reset
