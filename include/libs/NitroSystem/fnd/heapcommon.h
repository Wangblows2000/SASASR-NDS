#ifndef LIBS_NITROSYSTEM_FND_HEAPCOMMON_H
#define LIBS_NITROSYSTEM_FND_HEAPCOMMON_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSystem/fnd/expheap.h"
#include "libs/NitroSystem/fnd/list.h"

typedef struct NNSFndList NNSFndList;
typedef struct W42HeapHead_FindContainHeap W42HeapHead_FindContainHeap;
typedef struct W42HeapHead_NNSi_FndInitHeapHead W42HeapHead_NNSi_FndInitHeapHead;
typedef struct W42Link W42Link;

struct W42HeapHead_FindContainHeap {
    u32 sig;
    W42Link link;
    NNSFndList children;
    u32 start;
    u32 end;
    union {
        u32 word;
        struct {
            u32 opt : 8;
            u32 rest : 24;
        } bits;
    } attr;
};

struct W42HeapHead_NNSi_FndInitHeapHead {
    u32 sig;
    W42Link link;
    NNSFndList children;
    u32 start;
    u32 end;
    union {
        u32 word;
        struct {
            u32 opt : 8;
            u32 rest : 24;
        } bits;
    } attr;
};

#ifdef __cplusplus
extern "C" {
#endif

extern s32 sRootListInitialized;
extern NNSFndList sRootList;

W42HeapHead_FindContainHeap *FindContainHeap(NNSFndList *l, u32 addr);
s32 FindListContainHeap(s32 p0);
void NNSi_FndInitHeapHead(W42HeapHead_NNSi_FndInitHeapHead *h, u32 sig, u32 start, u32 end, u16 opt);
void NNSi_FndFinalizeHeap(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_FND_HEAPCOMMON_H */
