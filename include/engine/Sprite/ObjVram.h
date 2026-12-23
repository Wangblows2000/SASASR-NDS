#ifndef ENGINE_SPRITE_OBJVRAM_H
#define ENGINE_SPRITE_OBJVRAM_H

#include <nitro/types.h>
#include "base.h"

typedef struct ObjVramHeap ObjVramHeap;
typedef struct ObjVramRun ObjVramRun;

struct ObjVramRun {
    /* 000 */ u16 next;
    /* 002 */ u16 count;
};

struct ObjVramHeap {
    /* 000 */ u16 blockSize;  /* 20, 40, 80 or 100: OBJ 1D boundary for 32K, 64K, 128K, 256K */
    /* 002 */ u16 blockShift;  /* 5..8 */
    /* 004 */ u16 firstFree;
    /* 006 */ u16 end;  /* block count (max 400); end of the free list */
    /* 008 */ u32 size;
    /* 00c */ u32 usedSize;
    /* 010 */ ObjVramRun runs[0x401];  /* indexed by first block */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sObjVramMain[];
extern u8 sObjVramSub[];

void ObjVramHeap_Init(ObjVramHeap *p, u32 size);
u32 ObjVramHeap_Alloc(ObjVramHeap *p, u32 size);
void ObjVramHeap_Free(ObjVramHeap *p, u32 addr);
void ObjVram_Init(s32 p0, s32 p1);
void ObjVram_Alloc(s32 p0, s32 p1);
void ObjVram_Free(s32 p0, s32 p1);
void ObjVram_unk_0203f56c(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_SPRITE_OBJVRAM_H */
