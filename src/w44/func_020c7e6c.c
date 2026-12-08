#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u32 fileSize;
    u8 padc[0x38 - 0xc];
    u32 base;
    u32 ofs[1];
} UnkWaveArc_020c7e6c;

BOOL func_020d9b08(UnkWaveArc_020c7e6c *arc, u32 idx);
u32 func_020d9ae4(UnkWaveArc_020c7e6c *arc);
void func_020d9ae8(UnkWaveArc_020c7e6c *arc, u32 idx, void *data);
void *func_020c794c(void *h, u32 size, void (*cb)(void *, u32, u32, u32), u32 arg0, u32 arg1);
int func_020c774c(u32 idx, void *dst, int size, u32 ofs);
void func_020d7510(void *p, u32 size);
void func_020c7e40(void *p, u32 size, u32 arc, u32 idx);

BOOL func_020c7e6c(UnkWaveArc_020c7e6c *arc, u32 idx, u32 fileIdx, void *heap) {
    u32 n;
    u32 ofs;
    u32 end;
    u32 size;
    void *p;
    if (func_020d9b08(arc, idx)) {
        return TRUE;
    }
    n = func_020d9ae4(arc);
    ofs = arc->ofs[arc->base + idx];
    if (idx < n - 1) {
        end = arc->ofs[arc->base + idx + 1];
    } else {
        end = arc->fileSize;
    }
    size = end - ofs;
    if (heap == NULL) {
        return FALSE;
    }
    p = func_020c794c(heap, size + 0x20, func_020c7e40, (u32)arc, idx);
    if (p == NULL) {
        return FALSE;
    }
    if (func_020c774c(fileIdx, p, size, ofs) != size) {
        return FALSE;
    }
    func_020d7510(p, size);
    func_020d9ae8(arc, idx, p);
    return TRUE;
}

#pragma thumb reset
