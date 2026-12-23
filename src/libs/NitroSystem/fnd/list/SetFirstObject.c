#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *prev;
    void *next;
} UnkStruct_020c0208_link;

typedef struct {
    void *head;
    void *tail;
    u16 count;
    u16 offset;
} UnkStruct_020c0208;

void SetFirstObject(UnkStruct_020c0208 *l, void *obj) {
    UnkStruct_020c0208_link *lk = (UnkStruct_020c0208_link *)((u8 *)obj + l->offset);
    lk->next = 0;
    lk->prev = 0;
    l->head = obj;
    l->tail = obj;
    l->count++;
}

#pragma thumb reset
