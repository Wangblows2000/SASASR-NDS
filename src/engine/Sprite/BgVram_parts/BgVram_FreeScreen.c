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

#pragma thumb on

extern BgVramHeap sBgVramMain;
extern BgVramHeap sBgVramSub;

static inline void Merge(BgVramHeap *m) {
    u32 j;
    u32 i;
    for (i = 0; m->blocks[i].isValid == 1; i++) {
        if (m->blocks[i].isUsed == 0 && m->blocks[i + 1].isValid == 1 && m->blocks[i + 1].isUsed == 0) {
            m->blocks[i].size += m->blocks[i + 1].size;
            for (j = i + 1; j < m->blockCount - 1; j++) {
                m->blocks[j].address = m->blocks[j + 1].address;
                m->blocks[j].size = m->blocks[j + 1].size;
                m->blocks[j].isUsed = m->blocks[j + 1].isUsed;
                m->blocks[j].isValid = m->blocks[j + 1].isValid;
            }
            m->blocks[j].isValid = 0;
            m->blocks[j].address = 0;
            m->blocks[j].isUsed = 0;
            m->blocks[j].size = 0;
            i--;
            m->blockCount--;
        }
    }
}

static inline void Free(BgVramHeap *m, u32 addr) {
    u32 i;
    for (i = 0; i < m->blockCount; i++) {
        if (m->blocks[i].isUsed == 1 && (addr << 11) == m->blocks[i].address) {
            m->blocks[i].isUsed = 0;
            m->usedSize -= m->blocks[i].size;
            break;
        }
    }
    Merge(m);
}

void BgVram_FreeScreen(u32 flags, u32 addr) {
    if (flags & 1) {
        Free(&sBgVramMain, addr);
    }
    if (flags & 2) {
        Free(&sBgVramSub, addr);
    }
}

#pragma thumb reset
