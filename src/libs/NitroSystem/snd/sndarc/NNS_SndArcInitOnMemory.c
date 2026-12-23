#include <nitro/types.h>
#include <w44/sndfile.h>

#pragma thumb on

void MIi_CpuCopy32(const void *src, void *dst, u32 size);

static inline void *Ofs(const void *base, u32 ofs) {
    if (ofs == 0) {
        return NULL;
    }
    return (u8 *)base + ofs;
}

void NNS_SndArcInitOnMemory(W44StrmFile *p, const void *data) {
    u32 i;
    MIi_CpuCopy32(data, p, 0x30);
    p->symb = (W44Symb *)Ofs(data, p->symbOfs);
    p->fat = (W44Fat *)Ofs(data, p->fatOfs);
    p->info = Ofs(data, p->infoOfs);
    p->f9c = 0;
    for (i = 0; i < p->fat->count; i++) {
        W44FatEntry *e = &p->fat->entries[i];
        e->data = Ofs(data, e->ofs);
    }
    p->opened = 0;
    sCurrent = p;
}

#pragma thumb reset
