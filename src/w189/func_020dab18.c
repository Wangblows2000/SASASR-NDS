#include <nitro/types.h>
#include "w189/cblist.h"

#pragma thumb on
void func_020dab18(CbNode_w189 **head, CbNode_w189 *n)
{
    u32 e;
    CbNode_w189 *cur;
    CbNode_w189 *prev;
    if (head != NULL) {
        e = func_020d83fc();
        prev = cur = *head;
        while (cur != NULL) {
            if (cur == n) {
                if (cur == prev) {
                    *head = cur->next;
                } else {
                    prev->next = cur->next;
                }
                break;
            }
            prev = cur;
            cur = cur->next;
        }
        func_020d8410(e);
    }
}
#pragma thumb reset
