#ifndef ENGINE_SPRITE_BGVRAM_H
#define ENGINE_SPRITE_BGVRAM_H

#include <nitro/types.h>
#include "base.h"

typedef struct BgVramBlock BgVramBlock;
typedef struct BgVramHeap BgVramHeap;

struct BgVramBlock {
    /* 000 */ u32 address;
    /* 004 */ u32 size;
    /* 008 */ u32 isUsed;
    /* 00c */ u32 isValid;  /* entry is part of the list */
};

struct BgVramHeap {
    /* 000 */ BgVramBlock blocks[16];  /* sorted by address */
    /* 100 */ u32 blockCount;
    /* 104 */ u32 size;
    /* 108 */ u32 usedSize;
};

#ifdef __cplusplus
extern "C" {
#endif

extern BgVramHeap *sBgVramMain;
extern BgVramHeap *sBgVramSub;

void BgVramHeap_Init(BgVramHeap *p, s32 a);
u32 BgVramHeap_AllocChar(BgVramHeap *m, u32 size);
u32 BgVramHeap_AllocScreen(BgVramHeap *p, u32 size);
void BgVram_Init(s32 p0, s32 p1);
void BgVram_AllocChar(s32 p0, s32 p1);
void BgVram_AllocScreen(s32 p0, s32 p1);
void BgVram_FreeChar(u32 flags, u32 addr);
void BgVram_FreeScreen(u32 flags, u32 addr);
void BgVram_unk_0203dd70(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_SPRITE_BGVRAM_H */
