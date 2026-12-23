#include <nitro/types.h>

typedef struct {
    void *head;
    u8 *tail;
    u16 count;
    u16 linkOfs;
} UnkList_020c0224;

typedef struct {
    void *prev;
    void *next;
} UnkLink_020c0224;

void SetFirstObject(UnkList_020c0224 *l, void *obj);

#pragma thumb on
void NNS_FndAppendListObject(UnkList_020c0224 *l, u8 *obj) {
    UnkLink_020c0224 *lk;
    if (l->head == NULL) {
        SetFirstObject(l, obj);
        return;
    }
    lk = (UnkLink_020c0224 *)(obj + l->linkOfs);
    lk->prev = l->tail;
    lk->next = NULL;
    ((UnkLink_020c0224 *)(l->tail + l->linkOfs))->next = obj;
    l->tail = obj;
    l->count++;
}
#pragma thumb reset
