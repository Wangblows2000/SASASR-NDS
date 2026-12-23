#include <nitro/types.h>
#include "w189/cblist.h"

#pragma thumb on
void PMi_DeleteList(CbNode_w189 **head, CbNode_w189 *n)
{
    u32 e;
    CbNode_w189 *cur;
    CbNode_w189 *prev;
    if (head != NULL) {
        e = OS_DisableInterrupts();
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
        OS_RestoreInterrupts(e);
    }
}
#pragma thumb reset
