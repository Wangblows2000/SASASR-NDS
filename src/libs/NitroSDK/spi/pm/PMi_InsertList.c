#include <nitro/types.h>
#include "w189/cblist.h"

#pragma thumb on
void PMi_InsertList(CbNode_w189 **head, CbNode_w189 *n, s32 key, s32 mode)
{
    u32 e;
    CbNode_w189 *cur;
    CbNode_w189 *prev;
    if (head != NULL) {
        n->key = key;
        e = OS_DisableInterrupts();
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
        OS_RestoreInterrupts(e);
    }
}
#pragma thumb reset
