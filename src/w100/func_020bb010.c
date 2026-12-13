#include <nitro/types.h>

#pragma thumb on

#define SW16(x) ((u16)(((x) >> 8) | ((x) << 8)))

typedef struct {
    u32 src;       /* 0x00 */
    u16 count;     /* 0x04 */
    u16 id;        /* 0x06 */
    u16 total;     /* 0x08 */
    u16 len;       /* 0x0a */
    u16 start[8];  /* 0x0c */
    u16 end[8];    /* 0x1c */
    u32 time;      /* 0x2c */
    u8 *data;      /* 0x30 */
    u8 *buf;       /* 0x34 */
} UnkStruct_021225d0;

typedef struct {
    u8 pad0[0x14];
    void *(*alloc)(u32 n);   /* 0x14 */
    u8 pad18[0x44 - 0x18];
    void (*free)(void *p);   /* 0x44 */
} UnkStruct_02121dd8_bb010;

extern UnkStruct_021225d0 data_021225d0[8];
extern UnkStruct_02121dd8_bb010 data_02121dd8;
u64 func_020d7dd8(void);
void func_020d5368(const void *src, void *dst, u32 n);

u8 *func_020bb010(u8 *ip, BOOL *done) {
    UnkStruct_021225d0 *f = 0;
    UnkStruct_021225d0 *p;
    u32 i;
    u16 id;
    u32 src;
    u32 flags;
    u32 dlen;
    u32 off;
    u32 hl;
    u32 end;
    u32 boff;
    u32 n;
    u32 total;
    u8 *hdr;

    *done = 0;
    flags = SW16(*(u16 *)(ip + 6));
    if (!(flags & 0x3fff)) return ip;
    hl = (ip[0] & 0xf) << 2;
    id = *(u16 *)(ip + 4);
    src = ((u32)SW16(*(u16 *)(ip + 0xc)) << 16) | SW16(*(u16 *)(ip + 0xe));
    for (i = 0, p = data_021225d0; i < 8; i++, p++) {
        if (p->count != 0 && p->src == src && p->id == id) break;
        if (p->count == 0 && f == 0) f = p;
    }
    dlen = SW16(*(u16 *)(ip + 2)) - hl;
    off = flags & 0x1fff;
    boff = off << 3;
    end = dlen + boff;
    if (i == 8) {
        if (f == 0 || end > 0x1000) return 0;
        p = f;
        f->buf = data_02121dd8.alloc(hl + 0x1000 + 0xe);
        if (f->buf == 0) return 0;
        f->src = src;
        f->id = id;
        f->total = 0;
        f->time = (u32)(func_020d7dd8() >> 16);
        f->data = f->buf + 0xe + hl;
        func_020d5368(ip, f->buf + 0xe, hl);
    }
    if (p->count == 8 || end > 0x1000) {
        p->count = 0;
        data_02121dd8.free(p->buf);
        return 0;
    }
    n = off + ((dlen + 7) >> 3);
    if (!(flags & 0x2000)) {
        p->len = end;
        p->total = n;
    }
    p->start[p->count] = off;
    p->end[p->count] = n;
    p->count++;
    func_020d5368(ip + hl, p->data + boff, dlen);
    total = p->total;
    if (total == 0) return 0;
    src = 0;
    for (flags = 0; flags < p->count;) {
        if (p->start[flags] <= src && src < p->end[flags]) {
            src = p->end[flags];
            flags = 0;
        } else {
            flags++;
        }
    }
    if (src < total) return 0;
    hdr = p->buf + 0xe;
    *(u16 *)(hdr + 2) = SW16((u16)(p->len + ((hdr[0] & 0xf) << 2)));
    p->count = 0;
    *done = 1;
    return hdr;
}

#pragma thumb reset
