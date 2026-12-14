#include <nitro/types.h>

typedef struct {
    void *ctx;
    void (*read)(void *ctx, void *buf, u32 off, u32 size);
} Reader_020dca88;

typedef struct {
    void *ctx;
    u8 *(*alloc)(void *ctx, u32 size, u32 align);
} Alloc_020dca88;

typedef struct {
    u32 off;
    u32 size;
} Pair_020dca88;

typedef struct {
    u32 base;               /* 0x00 */
    u8 *data;               /* 0x04 */
    u32 total;              /* 0x08 */
    Pair_020dca88 sec[4];   /* 0x0c */
} Out_020dca88;

typedef struct {
    u32 top;
    u32 bottom;
} Fat_020dca88;

typedef struct {
    u8 pad[0x18];
    u32 file_id;
    u32 pad1c;
} Ovl_020dca88;

void func_020d5174(void *dst, int v, u32 n);

#pragma thumb on

typedef struct {
    u8 pad[0x40];
    u32 fnt_ofs, fnt_len, fat_ofs, fat_len, ov9_ofs, ov9_len, ov7_ofs, ov7_len;
} Hdr_020dca88;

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

BOOL func_020dca88(Out_020dca88 *s, Alloc_020dca88 *al, Reader_020dca88 *rd, u32 base, u32 off2) {
    u8 bA[0x60];
    u8 bB[0x60];
    Pair_020dca88 tab[4];
    u32 tmp[2];
    u32 delta = off2 - base;
    BOOL diff = delta != 0;
    u32 cnt = 0;
    u32 relbase;
    int i;
    u32 total;
    u8 *p;
    const Hdr_020dca88 *h;

    s->base = base;
    s->data = NULL;
    s->total = 0;
    h = (const Hdr_020dca88 *)bA;
    rd->read(rd->ctx, (void *)h, base, 0x60);
    s->sec[0].off = Rd32_020dca88(&h->fat_ofs);
    s->sec[0].size = Rd32_020dca88(&h->fat_len);
    s->sec[1].off = Rd32_020dca88(&h->fnt_ofs);
    s->sec[1].size = Rd32_020dca88(&h->fnt_len);
    h = (const Hdr_020dca88 *)bB;
    rd->read(rd->ctx, (void *)h, off2, 0x60);
    s->sec[2].off = delta + Rd32_020dca88(&h->ov9_ofs);
    s->sec[2].size = Rd32_020dca88(&h->ov9_len);
    s->sec[3].off = delta + Rd32_020dca88(&h->ov7_ofs);
    s->sec[3].size = Rd32_020dca88(&h->ov7_len);
    relbase = h->fat_ofs + delta;
    if (diff) {
        cnt = (s->sec[2].size + s->sec[3].size) >> 5;
    }
    total = 0;
    total += 4;
    for (i = 0; i < 4; i++) {
        tab[i].off = total;
        tab[i].size = s->sec[i].size;
        if (i == 0) {
            tab[i].size += cnt * 8;
        }
        tab[i].size = (tab[i].size + 0x1f) & ~0x1f;
        total += tab[i].size + 4;
    }
    s->total = total;
    if (al == NULL) {
        goto end;
    }
    s->data = al->alloc(al->ctx, total, 4);
    if (s->data == NULL) {
        goto end;
    }
    p = s->data;
    Wr32_020dca88(p, s->base);
    p += 4;
    for (i = 0; i < 4; i++) {
        u32 sz = s->sec[i].size;
        u32 pad = tab[i].size - sz;
        Wr32_020dca88(p, sz);
        p += 4;
        rd->read(rd->ctx, p, s->base + s->sec[i].off, sz);
        p += sz;
        func_020d5174(p, 0, pad);
        p += pad;
    }
    if (diff) {
        u32 k = s->sec[0].size >> 3;
        u32 end = k + cnt;
        u8 *rel = s->data + tab[0].off;
        Fat_020dca88 *rt = (Fat_020dca88 *)(rel + 4);
        Wr32_020dca88(rel, end << 3);
        for (i = 2; i < 4; i++) {
            Ovl_020dca88 *ov = (Ovl_020dca88 *)(s->data + (tab[i].off + 4));
            u32 n = s->sec[i].size >> 5;
            u32 q;
            for (q = 0; q < n; q++) {
                if (k < end) {
                    Ovl_020dca88 *e = &ov[q];
                    rd->read(rd->ctx, tmp, s->base + relbase + e->file_id * 8, 8);
                    Wr32_020dca88(&rt[k].top, tmp[0] + delta);
                    Wr32_020dca88(&rt[k].bottom, tmp[1] + delta);
                    Wr32_020dca88(&e->file_id, k);
                    k++;
                }
            }
        }
    }
end:
    return s->data != NULL;
}

#pragma thumb reset
