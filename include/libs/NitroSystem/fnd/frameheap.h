#ifndef LIBS_NITROSYSTEM_FND_FRAMEHEAP_H
#define LIBS_NITROSYSTEM_FND_FRAMEHEAP_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSystem/fnd/expheap.h"
#include "libs/NitroSystem/fnd/list.h"

typedef struct NNSiFndFrmHeapHead NNSiFndFrmHeapHead;
typedef struct NNSiFndFrmHeapState NNSiFndFrmHeapState;
typedef struct UnkFrmHead_020c0790 UnkFrmHead_020c0790;
typedef struct UnkFrmHeap_020c0790 UnkFrmHeap_020c0790;
typedef struct UnkFrm_020c07bc UnkFrm_020c07bc;
typedef struct UnkFrm_020c07fc UnkFrm_020c07fc;
typedef struct UnkStruct_020c0838 UnkStruct_020c0838;
typedef struct UnkStruct_020c0848 UnkStruct_020c0848;
typedef struct W42HeapHead_InitFrameHeap W42HeapHead_InitFrameHeap;
typedef struct W42Link W42Link;
typedef struct W42List W42List;

#define FRAME_COUNTER         (*(vu32 *)DSSHARED(0x02fffc3c))   /* vblank count, all times below use it */

struct NNSiFndFrmHeapHead {
    /* 000 */ void *headAllocator;  /* next address from the start */
    /* 004 */ void *tailAllocator;  /* end of the free range */
    /* 008 */ NNSiFndFrmHeapState *pState;
};

struct NNSiFndFrmHeapState {
    /* 000 */ u32 tagName;  /* not read here */
    /* 004 */ void *headAllocator;  /* not read here */
    /* 008 */ void *tailAllocator;  /* reset by FreeTail */
    /* 00c */ struct NNSiFndFrmHeapState *pPrevState;
};

struct UnkFrm_020c07bc {
    u32 head;
    u32 tail;
};

struct UnkFrm_020c07fc {
    u32 head;
    u32 tail;
};

struct UnkStruct_020c0838 {
    u8 pad[0x18];
    void *start;
};

struct UnkStruct_020c0848 {
    u8 pad[0x1c];
    void *end;
};

struct W42HeapHead_InitFrameHeap {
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
};

struct UnkFrmHead_020c0790 {
    u32 head;
    u32 tail;
    void *state;
};

struct UnkFrmHeap_020c0790 {
    W42HeapHead_InitFrameHeap head;
    UnkFrmHead_020c0790 frm;
};

#ifdef __cplusplus
extern "C" {
#endif

UnkFrmHeap_020c0790 *InitFrameHeap(UnkFrmHeap_020c0790 *h, u32 end, u16 opt);
void *AllocFromHead_frameheap(UnkFrm_020c07bc *f, u32 size, s32 align);
void *AllocFromTail_frameheap(UnkFrm_020c07fc *f, u32 size, s32 align);
void FreeHead(UnkStruct_020c0838 *heap);
void FreeTail(UnkStruct_020c0848 *heap);
void *NNS_FndCreateFrmHeapEx(void *start, u32 size, u16 opt);
void NNS_FndDestroyFrmHeap(s32 p0);
void *NNS_FndAllocFromFrmHeapEx(void *heap, u32 size, s32 align);
void NNS_FndFreeToFrmHeap(s32 p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_FND_FRAMEHEAP_H */
