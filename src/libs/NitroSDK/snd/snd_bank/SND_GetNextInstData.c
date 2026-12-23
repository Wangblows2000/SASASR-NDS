#include <nitro/types.h>

typedef struct {
    u8 _0[0x38];
    u32 count;     /* 0x38 */
    u32 tab[1];    /* 0x3c */
} UnkStruct_020d99f0;

typedef struct {
    u16 a, b, c, d, e;
} UnkHdr_020d99f0;

typedef struct {
    u16 _0;
    u16 a, b, c, d, e, f;
} UnkEnt10_020d99f0;

typedef struct {
    u8 _0[8];
    u16 a, b, c, d, e, f;
} UnkEnt11_020d99f0;

typedef union {
    struct {
        u8 type;
        u8 _1;
        u16 a, b, c, d, e;
    } h;
    struct {
        u16 a, b, c, d, e, f;
    } r;
} UnkOut_020d99f0;

typedef struct {
    u32 blk;
    u32 sub;
} UnkIter_020d99f0;

#pragma thumb on
BOOL SND_GetNextInstData(const UnkStruct_020d99f0 *o, UnkOut_020d99f0 *out, UnkIter_020d99f0 *it) {
    while (it->blk < o->count) {
        u32 v = o->tab[it->blk];
        u32 off;
        out->h.type = v;
        off = v >> 8;
        switch (*(volatile u8 *)&out->h.type) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5: {
            const UnkHdr_020d99f0 *p = (const UnkHdr_020d99f0 *)((u8 *)o + off);
            out->h.a = p->a;
            out->h.b = p->b;
            out->h.c = p->c;
            out->h.d = p->d;
            out->h.e = p->e;
            it->blk++;
            return TRUE;
        }
        case 0x10: {
            const u8 *b = (const u8 *)o + off;
            while (it->sub < b[1] - b[0] + 1) {
                UnkEnt10_020d99f0 *q = (UnkEnt10_020d99f0 *)(b + it->sub * 12);
                out->r.a = q->a;
                out->r.b = q->b;
                out->r.c = q->c;
                out->r.d = q->d;
                out->r.e = q->e;
                out->r.f = q->f;
                it->sub++;
                return TRUE;
            }
            break;
        }
        case 0x11: {
            const u8 *b = (const u8 *)o + off;
            while (it->sub < 8) {
                UnkEnt11_020d99f0 *q;
                if (b[it->sub] == 0) {
                    break;
                }
                q = (UnkEnt11_020d99f0 *)(b + it->sub * 12);
                out->r.a = q->a;
                out->r.b = q->b;
                out->r.c = q->c;
                out->r.d = q->d;
                out->r.e = q->e;
                out->r.f = q->f;
                it->sub++;
                return TRUE;
            }
            break;
        }
        }
        it->sub = 0;
        it->blk++;
    }
    return FALSE;
}
#pragma thumb reset
