#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u32 fileSize;
    u8 padc[0x38 - 0xc];
    u32 base;
    u32 ofs[1];
} UnkWaveArc_020c7e6c;

BOOL SND_GetWaveDataAddress(UnkWaveArc_020c7e6c *arc, u32 idx);
u32 SND_GetWaveDataCount(UnkWaveArc_020c7e6c *arc);
void SND_SetWaveDataAddress(UnkWaveArc_020c7e6c *arc, u32 idx, void *data);
void *NNS_SndHeapAlloc(void *h, u32 size, void (*cb)(void *, u32, u32, u32), u32 arg0, u32 arg1);
int NNS_SndArcReadFile(u32 idx, void *dst, int size, u32 ofs);
void DC_StoreRange(void *p, u32 size);
void SingleWaveDisposeCallback(void *p, u32 size, u32 arc, u32 idx);

BOOL LoadSingleWave(UnkWaveArc_020c7e6c *arc, u32 idx, u32 fileIdx, void *heap) {
    u32 n;
    u32 ofs;
    u32 end;
    u32 size;
    void *p;
    if (SND_GetWaveDataAddress(arc, idx)) {
        return TRUE;
    }
    n = SND_GetWaveDataCount(arc);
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
    p = NNS_SndHeapAlloc(heap, size + 0x20, SingleWaveDisposeCallback, (u32)arc, idx);
    if (p == NULL) {
        return FALSE;
    }
    if (NNS_SndArcReadFile(fileIdx, p, size, ofs) != size) {
        return FALSE;
    }
    DC_StoreRange(p, size);
    SND_SetWaveDataAddress(arc, idx, p);
    return TRUE;
}

#pragma thumb reset
