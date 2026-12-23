#include <nitro/types.h>
#include "engine/Sprite/ObjVram.h"
#include "libs/NitroSDK/fx/fx_cp.h"

#pragma thumb on

void ObjVramHeap_Init(ObjVramHeap *p, u32 size) {
    u32 n;
    u16 m;
    p->blockSize = size >> 10;
    p->blockShift = 0;
    if (p->blockSize > 0x80) {
        p->blockSize = 0x100;
        p->blockShift = 8;
    } else if (p->blockSize > 0x40) {
        p->blockSize = 0x80;
        p->blockShift = 7;
    } else if (p->blockSize > 0x20) {
        p->blockSize = 0x40;
        p->blockShift = 6;
    } else {
        p->blockSize = 0x20;
        p->blockShift = 5;
    }
    n = FX_DivS32(size, p->blockSize);
    if (n > 0x400) {
        n = 0x400;
    }
    m = n;
    p->runs[0].next = m;
    p->runs[0].count = m;
    p->runs[n].next = m;
    p->runs[n].count = 0;
    p->firstFree = 0;
    p->end = m;
    p->size = size;
    p->usedSize = 0;
}

u32 ObjVramHeap_Alloc(ObjVramHeap *p, u32 size) {
    u32 mask = p->blockSize - 1;
    u32 blocks;
    u32 cur, prev, end;
    size = (size + mask) & ~mask;
    blocks = (u16)(size >> p->blockShift);
    end = p->end;
    cur = p->firstFree;
    prev = cur;
    while (cur != end) {
        u32 s = p->runs[cur].count;
        if (s >= blocks) {
            if (blocks == s) {
                if (cur == prev) {
                    p->firstFree = p->runs[cur].next;
                } else {
                    p->runs[prev].next = p->runs[cur].next;
                }
            } else {
                p->runs[cur + blocks].next = p->runs[cur].next;
                p->runs[cur + blocks].count = p->runs[cur].count - blocks;
                p->runs[cur].next = cur + blocks;
                p->runs[cur].count = blocks;
                if (cur == prev) {
                    p->firstFree = p->firstFree + blocks;
                } else {
                    p->runs[prev].next = cur + blocks;
                }
            }
            p->usedSize += size;
            return cur << p->blockShift;
        }
        prev = cur;
        cur = p->runs[cur].next;
    }
    return 0x1000000;
}

#pragma opt_propagation off
#pragma opt_dead_assignments off

void ObjVramHeap_Free(ObjVramHeap *p, u32 addr)
{
    u32 e;
    u16 size;
    u32 idx;
    s32 next;
    s32 cur;

    if (addr == 0x1000000) {
        return;
    }
    idx = (u16)(addr >> p->blockShift);
    size = p->runs[idx].count;
    for (cur = p->firstFree; cur != p->end; cur = next) {
        if (cur > idx) {
            if (p->firstFree == idx + size) {
                p->runs[idx].count = size + p->runs[p->firstFree].count;
                p->runs[idx].next = p->runs[p->firstFree].next;
            } else {
                p->runs[idx].next = p->firstFree;
            }
            p->firstFree = idx;
            break;
        }
        next = p->runs[cur].next;
        if (next > idx) {
            ObjVramRun *tab = p->runs; /* unused, but its address is computed in the original */
            e = idx + size;
            if (next == e) {
                p->runs[idx].next = p->runs[idx + size].next;
                p->runs[idx].count += p->runs[idx + size].count;
                p->runs[cur].next = idx;
                if (cur + p->runs[cur].count == idx) {
                    p->runs[cur].count += p->runs[idx].count;
                    p->runs[cur].next = p->runs[idx].next;
                }
            } else if (cur + p->runs[cur].count == idx) {
                p->runs[cur].count += size;
            } else {
                p->runs[idx].next = next;
                p->runs[cur].next = idx;
            }
            break;
        }
    }
    p->usedSize -= size << p->blockShift;
}

#pragma opt_dead_assignments reset
#pragma opt_propagation reset

void ObjVram_Init(s32 p0, s32 p1) {
    if ((1 & (s32)p0) != 0) {
        ObjVramHeap_Init((ObjVramHeap *)sObjVramMain, p1);
    }
    if ((2 & (s32)p0) != 0) {
        ObjVramHeap_Init((ObjVramHeap *)sObjVramSub, p1);
    }
}

u32 ObjVram_Alloc(s32 p0, s32 p1) {
    if (((s32)p0 & 1) != 0) {
        return ObjVramHeap_Alloc((ObjVramHeap *)sObjVramMain, p1);
    }
    return ObjVramHeap_Alloc((ObjVramHeap *)sObjVramSub, p1);
}

void ObjVram_Free(s32 p0, s32 p1) {
    if ((1 & (s32)p0) != 0) {
        ObjVramHeap_Free((ObjVramHeap *)sObjVramMain, p1);
    }
    if ((2 & (s32)p0) != 0) {
        ObjVramHeap_Free((ObjVramHeap *)sObjVramSub, p1);
    }
}

void ObjVram_unk_0203f56c(void) {
}

#pragma thumb reset

