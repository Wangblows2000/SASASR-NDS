#ifndef LIBS_NITROSYSTEM_SND_HEAP_H
#define LIBS_NITROSYSTEM_SND_HEAP_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSystem/fnd/list.h"

typedef struct NNSFndList NNSFndList;
typedef struct NNSSndHeap NNSSndHeap;

struct NNSSndHeap {
    /* 000 */ void *handle;  /* frame heap (NNSFndHeapHandle) */
    /* 004 */ NNSFndList sectionList;  /* link offset 0x0c, one section here: SaveState is not linked */
};

#ifdef __cplusplus
extern "C" {
#endif

s32 NNS_SndHeapCreate(s32 p0, s32 p1);
void NNS_SndHeapDestroy(u8 *p0);
void NNS_SndHeapClear(NNSSndHeap *h);
void *NNS_SndHeapAlloc(NNSSndHeap *h, u32 size, void (*cb)(void *, u32, u32, u32), u32 arg0, u32 arg1);
void InitHeapSection(s32 p0);
s32 InitHeap(u8 *p0, s32 p1);
s32 NewSection(u8 *p0);
void EraseSync(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_SND_HEAP_H */
