#include <nitro/types.h>
#include "libs/NitroSDK/wfs/wfs_format.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/wfs/types.h"
#include "libs/NitroSDK/wfs/wfs_child_archive.h"

typedef struct Ovl_020dca88 Ovl_020dca88;

struct Ovl_020dca88 {
    u8 pad[0x18];
    u32 file_id;
    u32 pad1c;
};

#pragma thumb on

static inline u32 Rd32_020dca88(const void *ptr) {
    const u8 *p = (const u8 *)ptr;
    return p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
}

static inline void Wr32_020dca88(void *ptr, u32 v) {
    u8 *p = (u8 *)ptr;
    p[0] = v;
    p[1] = v >> 8;
    p[2] = v >> 16;
    p[3] = v >> 24;
}

BOOL WFSi_BuildTable(WFSTable *s, Alloc_020dca88 *al, Reader_020dca88 *rd, u32 base, u32 off2) {
    u8 bA[0x60];
    u8 bB[0x60];
    WFSSection tab[4];
    u32 tmp[2];
    u32 delta = off2 - base;
    BOOL diff = delta != 0;
    u32 cnt = 0;
    u32 relbase;
    int i;
    u32 total;
    u8 *p;
    const WMCommandBuffer *h;

    s->origin = base;
    s->buffer = NULL;
    s->length = 0;
    h = (const WMCommandBuffer *)bA;
    rd->read(rd->ctx, (void *)h, base, 0x60);
    s->section[0].offset = Rd32_020dca88(&h->args[17]);
    s->section[0].length = Rd32_020dca88(&h->args[18]);
    s->section[1].offset = Rd32_020dca88(&h->args[15]);
    s->section[1].length = Rd32_020dca88(&h->args[16]);
    h = (const WMCommandBuffer *)bB;
    rd->read(rd->ctx, (void *)h, off2, 0x60);
    s->section[2].offset = delta + Rd32_020dca88(&h->args[19]);
    s->section[2].length = Rd32_020dca88(&h->args[20]);
    s->section[3].offset = delta + Rd32_020dca88(&h->args[21]);
    s->section[3].length = Rd32_020dca88(&h->args[22]);
    relbase = h->args[17] + delta;
    if (diff) {
        cnt = (s->section[2].length + s->section[3].length) >> 5;
    }
    total = 0;
    total += 4;
    for (i = 0; i < 4; i++) {
        tab[i].offset = total;
        tab[i].length = s->section[i].length;
        if (i == 0) {
            tab[i].length += cnt * 8;
        }
        tab[i].length = (tab[i].length + 0x1f) & ~0x1f;
        total += tab[i].length + 4;
    }
    s->length = total;
    if (al == NULL) {
        goto end;
    }
    s->buffer = al->alloc(al->ctx, total, 4);
    if (s->buffer == NULL) {
        goto end;
    }
    p = s->buffer;
    Wr32_020dca88(p, s->origin);
    p += 4;
    for (i = 0; i < 4; i++) {
        u32 sz = s->section[i].length;
        u32 pad = tab[i].length - sz;
        Wr32_020dca88(p, sz);
        p += 4;
        rd->read(rd->ctx, p, s->origin + s->section[i].offset, sz);
        p += sz;
        MI_CpuFill8(p, 0, pad);
        p += pad;
    }
    if (diff) {
        u32 k = s->section[0].length >> 3;
        u32 end = k + cnt;
        u8 *rel = s->buffer + tab[0].offset;
        WFSSection *rt = (WFSSection *)(rel + 4);
        Wr32_020dca88(rel, end << 3);
        for (i = 2; i < 4; i++) {
            Ovl_020dca88 *ov = (Ovl_020dca88 *)(s->buffer + (tab[i].offset + 4));
            u32 n = s->section[i].length >> 5;
            u32 q;
            for (q = 0; q < n; q++) {
                if (k < end) {
                    Ovl_020dca88 *e = &ov[q];
                    rd->read(rd->ctx, tmp, s->origin + relbase + e->file_id * 8, 8);
                    Wr32_020dca88(&rt[k].offset, tmp[0] + delta);
                    Wr32_020dca88(&rt[k].length, tmp[1] + delta);
                    Wr32_020dca88(&e->file_id, k);
                    k++;
                }
            }
        }
    }
end:
    return s->buffer != NULL;
}

static inline u32 Read32_020dcd94(u8 *p) {
    return p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
}

void WFSi_ParseTable(WFSTable *s) {
    u8 *d = s->buffer;
    u32 off = 0;
    int i;
    s->origin = Read32_020dcd94(d + off);
    off += 4;
    for (i = 0; i < 4; i++) {
        u32 size = Read32_020dcd94(d + off);
        off += 4;
        s->section[i].offset = off;
        s->section[i].length = size;
        off += (size + 0x1f) & ~0x1f;
        if (off > s->length) {
            OS_Terminate();
        }
    }
}

#pragma thumb reset

