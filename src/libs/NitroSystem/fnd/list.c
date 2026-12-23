#include <nitro/types.h>
#include "libs/NitroSystem/fnd/list.h"
#include "libs/NitroSystem/fnd/expheap.h"

#pragma thumb on

void NNS_FndInitList(u8 *p0, s32 p1) {
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u16 *)((u8 *)p0 + 0x8) = 0;
    *(u16 *)((u8 *)p0 + 0xa) = p1;
}

void SetFirstObject(NNSFndList *l, void *obj) {
    NNSFndLink *lk = (NNSFndLink *)((u8 *)obj + l->offset);
    lk->nextObject = 0;
    lk->prevObject = 0;
    l->headObject = obj;
    l->tailObject = obj;
    l->numObjects++;
}

void NNS_FndAppendListObject(NNSFndList *l, u8 *obj) {
    NNSFndLink *lk;
    if (l->headObject == NULL) {
        SetFirstObject(l, obj);
        return;
    }
    lk = (NNSFndLink *)(obj + l->offset);
    lk->prevObject = l->tailObject;
    lk->nextObject = NULL;
    ((NNSFndLink *)(l->tailObject + l->offset))->nextObject = obj;
    l->tailObject = obj;
    l->numObjects++;
}
#pragma thumb reset

/* intrusive doubly-linked list (link embedded at linkOfs in each object) */

#define W42_LINK(l, o) ((NNSiFndExpMBlockList *)((u8 *)(o) + (l)->linkOfs))

#pragma thumb on
void NNS_FndPrependListObject(W42List *l, void *obj) {
    NNSiFndExpMBlockList *lk;
    if (l->head == NULL) {
        SetFirstObject((NNSFndList *)l, obj);
        return;
    }
    lk = W42_LINK(l, obj);
    lk->head = NULL;
    lk->tail = l->head;
    W42_LINK(l, l->head)->head = obj;
    l->head = obj;
    l->count++;
}
#pragma thumb reset

/* intrusive doubly-linked list (link embedded at linkOfs in each object) */

#pragma thumb on
void NNS_FndInsertListObject(W42List *l, void *before, void *obj) {
    NNSiFndExpMBlockList *lk;
    void *prev;
    NNSiFndExpMBlockList *pl;
    if (before == NULL) {
        NNS_FndAppendListObject((NNSFndList *)l, obj);
        return;
    }
    if (before == l->head) {
        NNS_FndPrependListObject(l, obj);
        return;
    }
    lk = W42_LINK(l, obj);
    prev = W42_LINK(l, before)->head;
    pl = W42_LINK(l, prev);
    lk->head = prev;
    lk->tail = before;
    pl->tail = obj;
    W42_LINK(l, before)->head = obj;
    l->count++;
}
#pragma thumb reset

/* intrusive doubly-linked list (link embedded at linkOfs in each object) */

#define W42_LINK_NNS_FndRemoveListObject(l, o) ((W42Link *)((u8 *)(o) + (l)->linkOfs))

#pragma thumb on
void NNS_FndRemoveListObject(W42List *l, void *obj) {
    W42Link *lk = W42_LINK_NNS_FndRemoveListObject(l, obj);
    if (lk->prev == NULL)
        l->head = lk->next;
    else
        W42_LINK_NNS_FndRemoveListObject(l, lk->prev)->next = lk->next;
    if (lk->next == NULL)
        l->tail = lk->prev;
    else
        W42_LINK_NNS_FndRemoveListObject(l, lk->next)->prev = lk->prev;
    lk->prev = NULL;
    lk->next = NULL;
    l->count--;
}

s32 NNS_FndGetNextListObject(u8 *p0, s32 p1) {
    if ((s32)p1 == 0) {
        return *(u32 *)p0;
    }
    return *(u32 *)((u8 *)((s32)p1 + *(u16 *)((u8 *)p0 + 0xa)) + 0x4);
}

s32 NNS_FndGetPrevListObject(u8 *p0, s32 p1) {
    if ((s32)p1 == 0) {
        return *(u32 *)((u8 *)p0 + 0x4);
    }
    return *(u32 *)((u8 *)p1 + *(u16 *)((u8 *)p0 + 0xa));
}

#pragma thumb reset

