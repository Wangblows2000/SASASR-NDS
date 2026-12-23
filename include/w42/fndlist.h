#ifndef W42_FNDLIST_H
#define W42_FNDLIST_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* intrusive doubly-linked list (link embedded at linkOfs in each object) */
typedef struct {
    void *prev;
    void *next;
} W42Link;

typedef struct {
    void *head;
    void *tail;
    u16 count;
    u16 linkOfs;
} W42List;

#define W42_LINK(l, o) ((W42Link *)((u8 *)(o) + (l)->linkOfs))

typedef struct {
    u32 sig;
    W42Link link;
    W42List children;
    u32 start;
    u32 end;
    union {
        u32 word;
        struct {
            u32 opt : 8;
            u32 rest : 24;
        } bits;
    } attr;
} W42HeapHead;

void NNS_FndInitList(W42List *l, u16 ofs);
void SetFirstObject(W42List *l, void *obj);
void NNS_FndAppendListObject(W42List *l, void *obj);
void NNS_FndPrependListObject(W42List *l, void *obj);
void NNS_FndInsertListObject(W42List *l, void *before, void *obj);
void NNS_FndRemoveListObject(W42List *l, void *obj);
void *NNS_FndGetNextListObject(W42List *l, void *obj);

#ifdef __cplusplus
}
#endif

#endif
