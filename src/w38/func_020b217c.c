#include <nitro/types.h>

#pragma thumb on

typedef struct UnkNode_020b217c {
    u8 pad[0x24];
    struct UnkNode_020b217c *next;
} UnkNode_020b217c;

typedef struct {
    UnkNode_020b217c *head;
    UnkNode_020b217c *tail;
    s32 count;
} UnkList_020b217c;

BOOL func_020b217c(UnkList_020b217c *list, UnkNode_020b217c *item) {
    UnkNode_020b217c *p;
    UnkNode_020b217c *prev = 0;
    for (p = list->head; p != 0; p = p->next) {
        if (p == item) {
            if (prev != 0) {
                prev->next = p->next;
            }
            if (list->head == p) {
                list->head = p->next;
            }
            if (list->tail == p) {
                list->tail = prev;
            }
            list->count--;
            return TRUE;
        }
        prev = p;
    }
    return FALSE;
}

#pragma thumb reset
