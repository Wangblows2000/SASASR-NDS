#ifndef LIBS_NITROSYSTEM_FND_LIST_H
#define LIBS_NITROSYSTEM_FND_LIST_H

#include <nitro/types.h>
#include "base.h"

typedef struct NNSFndLink NNSFndLink;
typedef struct NNSFndList NNSFndList;
typedef struct NNSiFndExpHeapMBlockHead NNSiFndExpHeapMBlockHead;
typedef struct NNSiFndExpMBlockList NNSiFndExpMBlockList;
typedef struct W42List W42List;

struct NNSFndLink {
    /* 000 */ void *prevObject;
    /* 004 */ void *nextObject;
};

struct NNSFndList {
    /* 000 */ void *headObject;
    /* 004 */ void *tailObject;
    /* 008 */ u16 numObjects;
    /* 00a */ u16 offset;  /* of the NNSFndLink inside the object */
};

struct NNSiFndExpMBlockList {
    /* 000 */ NNSiFndExpHeapMBlockHead *head;
    /* 004 */ NNSiFndExpHeapMBlockHead *tail;
};

struct W42List {
    void *head;
    void *tail;
    u16 count;
    u16 linkOfs;
};

#ifdef __cplusplus
extern "C" {
#endif

void NNS_FndInitList(u8 *p0, s32 p1);
void SetFirstObject(NNSFndList *l, void *obj);
void NNS_FndAppendListObject(NNSFndList *l, u8 *obj);
void NNS_FndPrependListObject(W42List *l, void *obj);
void NNS_FndInsertListObject(W42List *l, void *before, void *obj);
void NNS_FndRemoveListObject(W42List *l, void *obj);
s32 NNS_FndGetNextListObject(u8 *p0, s32 p1);
s32 NNS_FndGetPrevListObject(u8 *p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_FND_LIST_H */
